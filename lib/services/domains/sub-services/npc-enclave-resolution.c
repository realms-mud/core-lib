//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/npc-enclave-campaigns.c";

/////////////////////////////////////////////////////////////////////////////
private nomask mapping npcCampaignRoundState(mapping payload,
    mapping campaign)
{
    return ([
        "replay": mappingp(payload) && mappingp(campaign) &&
            payload["phase"] == "orders" &&
            payload["round id"] != campaign["round id"] &&
            payload["round"] == campaign["round"] + 1 &&
            campaign["status"] == "orders" &&
            mappingp(payload["last round result"]) &&
            mappingp(campaign["orders"]) &&
            pointerp(campaign["participating units"]) &&
            sizeof(campaign["orders"]) ==
                sizeof(campaign["participating units"]),
        "advanced": mappingp(payload) && mappingp(campaign) &&
            payload["phase"] == "orders" &&
            payload["round id"] != campaign["round id"] &&
            campaign["last round id"] == payload["round id"] &&
            mappingp(campaign["last round result"])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping saveNpcCampaignRound(object player,
    string campaignId, mapping record, mapping payload, mapping campaign,
    mapping result)
{
    mapping ret = 0;
    mapping nextRoundPayload = payload + ([
        "phase": "orders",
        "round id": campaign["round id"],
        "round": campaign["round"],
        "last round result": result + ([])
    ]);
    mapping updated = 0;
    mixed failure = catch(updated =
        getEnclaveDataAccess()->compareAndSwapSharedCampaign(campaignId,
            record["revision"], "active", nextRoundPayload); nolog);

    if (!failure && mappingp(updated) &&
        player->saveDomainCampaignSnapshotForService())
    {
        ret = result;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping replayNpcCampaignRound(object player,
    mapping payload, mapping campaign, mapping result)
{
    mapping ret = 0;

    if (npcCampaignResultsMatch(payload["last round result"], result) &&
        mappingp(campaign) && campaign["round id"] == payload["round id"] &&
        campaign["round"] == payload["round"] &&
        player->saveDomainCampaignSnapshotForService())
    {
        ret = result;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping updateNpcCampaignCompletion(string campaignId,
    mapping record, mapping payload, mapping result)
{
    mapping updated = 0;
    mixed failure = catch(updated =
        getEnclaveDataAccess()->compareAndSwapSharedCampaign(campaignId,
            record["revision"], "completed",
            payload + ([ "phase": "resolved", "result": result + ([]) ]));
        nolog);

    if (!failure && mappingp(updated))
    {
        record = updated;
    }
    else
    {
        record = getEnclaveDataAccess()->loadSharedCampaign(campaignId);
    }
    return record;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping finishNpcCampaignCompletion(object player,
    mapping holdings, string location, string campaignId, mapping record,
    mapping result)
{
    mapping ret = 0;
    mapping payload = mappingp(record) ? record["payload"] : 0;

    if (mappingp(payload) &&
        npcCampaignResultsMatch(payload["result"], result) &&
        record["status"] == "completed" &&
        player->saveDomainCampaignSnapshotForService() &&
        settleNpcEnclaveCampaign(campaignId, result))
    {
        holdings[location]["last npc enclave campaign"] = campaignId;
        m_delete(holdings[location], "active npc enclave campaign");
        object service = getService("domain");
        if (objectp(service))
        {
            service->clearRemovedDomainUnitCommanderReferencesForPlayer(
                player, location);
        }
        if (player->saveDomainCampaignSnapshotForService())
        {
            ret = result;
            if (result["success"] &&
                function_exists("notifyCustomEvent", player))
            {
                catch(player->notifyCustomEvent("onNpcCampaignResolved");
                    nolog);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping completeNpcCampaign(object player, mapping holdings,
    string location, string campaignId, mapping record, mapping payload,
    mapping result)
{
    if (record["status"] == "active")
    {
        record = updateNpcCampaignCompletion(campaignId, record, payload,
            result);
    }
    return finishNpcCampaignCompletion(player, holdings, location,
        campaignId, record, result);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveNpcCampaignRound(object player,
    mapping holdings, string location, string campaignId, mapping roster,
    object service, mapping record, mapping payload, mapping campaign,
    mapping roundState)
{
    mapping ret = 0;
    string roundId = roundState["replay"] ? campaign["round id"] :
        payload["round id"];
    mapping result = service->resolveNpcDomainCampaignRound(roster,
        campaignId, roundId, 1);

    if (mappingp(result) &&
        (!roundState["advanced"] ||
            npcCampaignResultsMatch(campaign["last round result"], result)))
    {
        campaign = service->getActiveDomainCampaign(roster);
        if (roundState["replay"])
        {
            ret = replayNpcCampaignRound(player, payload, campaign, result);
        }
        else if (!result["campaign complete"])
        {
            ret = saveNpcCampaignRound(player, campaignId, record, payload,
                campaign, result);
        }
        else
        {
            ret = completeNpcCampaign(player, holdings, location, campaignId,
                record, payload, result);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolvePlayerNpcEnclaveCampaign(object player,
    mapping holdings, string location, string campaignId, mapping roster)
{
    mapping ret = 0;
    object service = getService("domain");
    mapping record = getEnclaveDataAccess()->loadSharedCampaign(campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;
    mapping campaign = mappingp(roster) &&
        mappingp(roster["campaigns"]) &&
        member(roster["campaigns"], campaignId) ?
        roster["campaigns"][campaignId] : 0;

    if (member(holdings, location) && mappingp(payload) &&
        payload["type"] == "npc enclave campaign" &&
        payload["attacker holding"] == location &&
        payload["target"] == "raider-frontier" &&
        record["participant"] == npcCampaignOwnerIdentity(player) &&
        record["holding"] == npcCampaignHoldingIdentity(location,
            "npc-enclave:raider-frontier") &&
        (holdings[location]["active npc enclave campaign"] == campaignId ||
            holdings[location]["last npc enclave campaign"] == campaignId) &&
        mappingp(campaign) && campaign["target"] == "raider-frontier" &&
        objectp(service))
    {
        mapping roundState = npcCampaignRoundState(payload, campaign);
        ret = resolveNpcCampaignRound(player, holdings, location, campaignId,
            roster, service, record, payload, campaign, roundState);
    }
    return ret;
}

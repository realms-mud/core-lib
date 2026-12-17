//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/npc-enclave-state.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCanCommandDomainForces(object player)
{
    string requiredResearch =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    int ret = objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int npcCampaignLocksHolding(mapping holdings,
    string location)
{
    return member(holdings, location) &&
        (stringp(holdings[location]["active domain campaign"]) ||
            stringp(holdings[location]["defending domain campaign"]) ||
            stringp(holdings[location]["active npc enclave campaign"]));
}

/////////////////////////////////////////////////////////////////////////////
private nomask int npcCampaignHasPendingProjects(mapping holdings,
    string location)
{
    return member(holdings, location) &&
        mappingp(holdings[location]["pending projects"]) &&
        sizeof(holdings[location]["pending projects"]) > 0;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string npcCampaignOwnerIdentity(object player)
{
    return "player:" + lower_case(player->RealName());
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string npcCampaignHoldingIdentity(string attacker,
    string defender)
{
    return attacker + "->" + defender;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int npcCampaignResultsMatch(mapping first, mapping second)
{
    int ret = mappingp(first) && mappingp(second) &&
        first["success"] == second["success"] &&
        first["objective"] == second["objective"] &&
        first["attack power"] == second["attack power"] &&
        first["defense power"] == second["defense power"] &&
        first["enemy casualties"] == second["enemy casualties"] &&
        mappingp(first["casualties"]) &&
        mappingp(second["casualties"]) &&
        sizeof(first["casualties"]) == sizeof(second["casualties"]) &&
        pointerp(first["retreated units"]) &&
        pointerp(second["retreated units"]) &&
        sizeof(first["retreated units"]) ==
            sizeof(second["retreated units"]);

    if (ret)
    {
        foreach (string unitId, int casualties in first["casualties"])
        {
            ret &&= member(second["casualties"], unitId) &&
                second["casualties"][unitId] == casualties;
        }
        for (int index = 0;
            index < sizeof(first["retreated units"]) && ret; index++)
        {
            ret = first["retreated units"][index] ==
                second["retreated units"][index];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPlayerNpcEnclaveCampaignTarget(
    mapping holdings, string location, string unitId, mapping roster)
{
    mapping ret = 0;
    mapping state = getNpcEnclaveState();
    mapping activeCampaign = 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ? roster["units"][unitId] : 0;
    object service = getService("domain");

    if (mappingp(roster) && objectp(service))
    {
        activeCampaign = service->getActiveDomainCampaign(roster);
    }

    if (member(holdings, location) && mappingp(state) &&
        state["defenders"] > 0 && state["enemy force"] > 0 &&
        !stringp(state["active campaign"]) &&
        mappingp(unit) && objectp(service) &&
        service->validDomainCampaignUnit(holdings, location, unit,
            "stationed") &&
        !npcCampaignLocksHolding(holdings, location) &&
        !npcCampaignHasPendingProjects(holdings, location) &&
        (!mappingp(activeCampaign) ||
            activeCampaign["status"] != "orders"))
    {
        ret = state + ([
            "target": "raider-frontier",
            "display name": "the Raider Frontier Enclave",
            "map description": "A timber palisade protects an inner "
                "compound, yard, and raider barracks."
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *getEligibleNpcCampaignUnits(object service,
    mapping holdings, string location, mapping roster)
{
    string *ret = ({});

    if (mappingp(roster) && mappingp(roster["units"]) && objectp(service))
    {
        foreach (string unitId, mapping unit in roster["units"])
        {
            if (service->validDomainCampaignUnit(holdings, location, unit,
                "stationed"))
            {
                ret += ({ unitId });
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping createNpcCampaignRecord(object player,
    string location, string campaignId, mapping campaign,
    mapping reservation)
{
    mapping payload = ([
        "type": "npc enclave campaign",
        "phase": "orders",
        "attacker holding": location,
        "target": "raider-frontier",
        "round id": campaign["round id"],
        "state revision": reservation["revision"]
    ]);
    mapping created = 0;
    mixed failure = catch(created =
        getEnclaveDataAccess()->createSharedCampaign(campaignId,
            npcCampaignOwnerIdentity(player),
            npcCampaignHoldingIdentity(location,
                "npc-enclave:raider-frontier"), payload); nolog);

    return (!failure && mappingp(created) && created["id"] == campaignId) ?
        ([ "record": created, "payload": payload ]) : 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void rollbackNpcCampaignStart(object player, object service,
    mapping holdings, string location, string campaignId, mapping roster,
    mapping campaign, mapping created, mapping payload)
{
    if (mappingp(created))
    {
        m_delete(holdings[location], "active npc enclave campaign");
        foreach (string participant in campaign["participating units"])
        {
            service->recallDomainUnit(roster, participant, campaignId);
        }
        catch(getEnclaveDataAccess()->compareAndSwapSharedCampaign(
            campaignId, created["revision"], "cancelled",
            payload + ([ "phase": "cancelled" ])); nolog);
        releaseNpcEnclaveCampaign(campaignId);
        player->saveDomainCampaignSnapshotForService();
    }
    else
    {
        foreach (string participant in campaign["participating units"])
        {
            service->recallDomainUnit(roster, participant, campaignId);
        }
        releaseNpcEnclaveCampaign(campaignId);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int saveNpcCampaignStart(object player, object service,
    mapping holdings, string location, string campaignId, mapping campaign,
    mapping roster, mapping created)
{
    int ret = 0;

    if (mappingp(created))
    {
        mapping record = created["record"];
        holdings[location]["active npc enclave campaign"] = campaignId;
        if (player->saveDomainCampaignSnapshotForService())
        {
            ret = 1;
            if (function_exists("notifyCustomEvent", player))
            {
                catch(player->notifyCustomEvent("onNpcCampaignStarted");
                    nolog);
            }
        }
        else
        {
            mapping payload = created["payload"];
            rollbackNpcCampaignStart(player, service, holdings, location,
                campaignId, roster, campaign, record, payload);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int configureNpcCampaign(mapping campaign,
    mapping reservation)
{
    int ret = mappingp(campaign) && mappingp(reservation);

    if (ret)
    {
        campaign["objective"] = "assault the Raider Frontier Enclave";
        campaign["enemy strength"] = reservation["defenders"];
        campaign["enemy force"] = reservation["enemy force"];
        campaign["target"] = "raider-frontier";
        campaign["target region"] = reservation["region"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int startPlayerNpcEnclaveCampaign(object player,
    mapping holdings, string location, string unitId, string campaignId,
    mapping roster)
{
    int ret = 0;
    object service = getService("domain");
    mapping target = getPlayerNpcEnclaveCampaignTarget(holdings, location,
        unitId, roster);
    mapping reservation = mappingp(target) && objectp(service) ?
        reserveNpcEnclaveCampaign(campaignId) : 0;

    if (playerCanCommandDomainForces(player) &&
        member(holdings, location) && mappingp(roster) &&
        mappingp(target) && mappingp(reservation) && objectp(service))
    {
        string *eligibleUnits = getEligibleNpcCampaignUnits(service,
            holdings, location, roster);
        if (service->startNpcDomainCampaign(roster, campaignId,
            eligibleUnits))
        {
            mapping campaign = roster["campaigns"][campaignId];
            configureNpcCampaign(campaign, reservation);
            mapping created = createNpcCampaignRecord(player, location,
                campaignId, campaign, reservation);

            if (saveNpcCampaignStart(player, service, holdings, location,
                campaignId, campaign, roster, created))
            {
                ret = 1;
            }
            else if (!mappingp(created))
            {
                rollbackNpcCampaignStart(player, service, holdings, location,
                    campaignId, roster, campaign, 0, 0);
            }
        }
        else
        {
            releaseNpcEnclaveCampaign(campaignId);
        }
    }
    else if (mappingp(reservation))
    {
        releaseNpcEnclaveCampaign(campaignId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int commitPlayerNpcEnclaveCampaignOrder(object player,
    mapping holdings, string location, string campaignId, string unitId,
    string order, mapping roster)
{
    int ret = 0;
    object service = getService("domain");
    mapping record = getEnclaveDataAccess()->loadSharedCampaign(campaignId);
    mapping campaign = mappingp(roster) &&
        mappingp(roster["campaigns"]) &&
        member(roster["campaigns"], campaignId) ?
        roster["campaigns"][campaignId] : 0;
    mapping payload = mappingp(record) ? record["payload"] : 0;

    if (member(holdings, location) && mappingp(payload) &&
        payload["type"] == "npc enclave campaign" &&
        payload["attacker holding"] == location &&
        record["participant"] == npcCampaignOwnerIdentity(player) &&
        record["holding"] == npcCampaignHoldingIdentity(location,
            "npc-enclave:raider-frontier") &&
        record["status"] == "active" &&
        holdings[location]["active npc enclave campaign"] == campaignId &&
        mappingp(campaign) && campaign["target"] == "raider-frontier" &&
        payload["round id"] == campaign["round id"] &&
        objectp(service) &&
        service->commitNpcDomainCampaignOrder(roster, campaignId, unitId,
            order))
    {
        ret = player->saveDomainCampaignSnapshotForService();
    }
    return ret;
}


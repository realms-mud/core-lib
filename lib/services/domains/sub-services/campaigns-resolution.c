//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/campaigns-outcomes.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCampaignIsLocallyActive(mapping holdings,
    string attackerLocation, string campaignId, mapping payload,
    mapping record)
{
    int active = member(holdings, attackerLocation) &&
        holdings[attackerLocation]["active domain campaign"] == campaignId &&
        mappingp(payload) && member(holdings, payload["defender holding"]) &&
        holdings[payload["defender holding"]]
            ["defending domain campaign"] == campaignId;
    int complete = mappingp(record) && record["status"] == "completed" &&
        member(holdings, attackerLocation) &&
        holdings[attackerLocation]["last domain campaign"] == campaignId &&
        mappingp(payload) && member(holdings, payload["defender holding"]) &&
        holdings[payload["defender holding"]]
            ["last defending campaign"] == campaignId;

    return active || complete;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCampaignResolutionIsAuthorized(object player,
    mapping holdings, string attackerLocation, string campaignId,
    mapping record, mapping payload)
{
    return mappingp(record) && mappingp(payload) &&
        member(holdings, attackerLocation) &&
        member(holdings, payload["defender holding"]) &&
        playerCampaignIsLocallyActive(holdings, attackerLocation,
            campaignId, payload, record) &&
        payload["attacker holding"] == attackerLocation &&
        record["participant"] ==
            "player:" + lower_case(player->RealName()) &&
        record["holding"] == attackerLocation + "->" +
            payload["defender holding"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping playerCampaignCombatContext(object player,
    mapping holdings, mapping payload)
{
    string attackerLocation = payload["attacker holding"];
    string defenderLocation = payload["defender holding"];
    string attackerId = payload["attacker unit id"];
    string defenderId = payload["defender unit id"];
    mapping attackerRoster =
        player->getDomainUnitRosterForService(attackerLocation);
    mapping defenderRoster =
        player->getDomainUnitRosterForService(defenderLocation);
    mapping attacker = mappingp(attackerRoster) &&
        mappingp(attackerRoster["units"]) &&
        member(attackerRoster["units"], attackerId) ?
        attackerRoster["units"][attackerId] : 0;
    mapping defender = mappingp(defenderRoster) &&
        mappingp(defenderRoster["units"]) &&
        member(defenderRoster["units"], defenderId) ?
        defenderRoster["units"][defenderId] : 0;
    object service = getService("domain");
    mapping attackerRecord = payload["attacker unit"];
    mapping defenderRecord = payload["defender unit"];

    return ([
        "attacker location": attackerLocation,
        "defender location": defenderLocation,
        "attacker id": attackerId,
        "defender id": defenderId,
        "attacker roster": attackerRoster,
        "defender roster": defenderRoster,
        "attacker": attacker,
        "defender": defender,
        "attacker record": attackerRecord,
        "defender record": defenderRecord,
        "attacker blueprint": mappingp(attackerRecord) &&
            objectp(service) ?
            service->getTroopBlueprint(attackerRecord["troop type"]) : 0,
        "defender blueprint": mappingp(defenderRecord) &&
            objectp(service) ?
            service->getTroopBlueprint(defenderRecord["troop type"]) : 0,
        "defender region": player->getDomainRegion(defenderLocation)
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCampaignCombatContextIsValid(mapping holdings,
    string campaignId, mapping payload, mapping context)
{
    mapping attacker = context["attacker"];
    mapping defender = context["defender"];
    mapping attackerRecord = context["attacker record"];
    mapping defenderRecord = context["defender record"];
    mapping edge = payload["target edge"];
    string attackerLocation = context["attacker location"];
    string defenderLocation = context["defender location"];

    return mappingp(attacker) && mappingp(defender) &&
        mappingp(attackerRecord) && mappingp(defenderRecord) &&
        mappingp(context["attacker blueprint"]) &&
        mappingp(context["defender blueprint"]) &&
        campaignUnitIsValid(holdings, attackerLocation, attacker,
            "mustered") &&
        attacker["deployment"] == "campaign:" + campaignId &&
        campaignUnitIsValid(holdings, defenderLocation, defender,
            "stationed") &&
        attacker["strength"] == attackerRecord["strength"] &&
        attacker["troop type"] == attackerRecord["troop type"] &&
        sameCampaignProvider(attacker["home provider"],
            attackerRecord["home provider"]) &&
        sameCampaignProvider(attacker["return station"],
            attackerRecord["return station"]) &&
        defender["strength"] == defenderRecord["strength"] &&
        defender["troop type"] == defenderRecord["troop type"] &&
        sameCampaignProvider(defender["home provider"],
            defenderRecord["home provider"]) &&
        sameCampaignProvider(defender["station"],
            defenderRecord["station"]) &&
        mappingp(edge) &&
        campaignEdgeIsOpen(context["defender region"], edge["segment"],
            edge["direction"], edge["destination"]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping calculatePlayerCampaignResult(mapping payload,
    mapping context)
{
    mapping attacker = context["attacker"];
    mapping defender = context["defender"];
    mapping attackerBlueprint = context["attacker blueprint"];
    mapping defenderBlueprint = context["defender blueprint"];
    string attackerId = context["attacker id"];
    string defenderId = context["defender id"];
    int attackPower = attacker["strength"] *
        attackerBlueprint["ground attack"];
    int defensePower = defender["strength"] *
        defenderBlueprint["defense"];
    int breach = attackPower > defensePower;

    return ([
        "success": breach,
        "breach": breach,
        "objective": breach ?
            "The assault breaches the mapped defense edge." :
            "The defenders hold the mapped edge.",
        "attack power": attackPower,
        "defense power": defensePower,
        "target edge": payload["target edge"],
        "attacker casualties": ([ attackerId:
            min(({ attacker["strength"], 1 + !breach })) ]),
        "defender casualties": ([ defenderId:
            min(({ defender["strength"], 1 })) ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping persistPlayerCampaignResolution(object player,
    mapping holdings, string campaignId, mapping record,
    mapping payload, mapping result)
{
    mapping ret = 0;
    mapping resolvedPayload = payload + ([
        "phase": "resolved",
        "result": result
    ]);
    mapping updated = commitCampaignOutcome(player, holdings, campaignId,
        record["revision"], resolvedPayload);

    if (mappingp(updated))
    {
        ret = result;
    }
    else
    {
        mapping refreshed = getCampaignDataAccess()->loadSharedCampaign(
            campaignId);
        if (mappingp(refreshed) && refreshed["status"] == "completed" &&
            mappingp(refreshed["payload"]["result"]) &&
            applyPlayerCampaignOutcome(player, holdings, campaignId,
                refreshed["payload"]) &&
            player->saveDomainCampaignSnapshotForService())
        {
            ret = refreshed["payload"]["result"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveActivePlayerCampaign(object player,
    mapping holdings, string campaignId, mapping record, mapping payload)
{
    mapping ret = 0;
    mapping context = playerCampaignCombatContext(player, holdings,
        payload);
    if (playerCampaignCombatContextIsValid(holdings, campaignId, payload,
        context))
    {
        mapping result = calculatePlayerCampaignResult(payload, context);
        ret = persistPlayerCampaignResolution(player, holdings, campaignId,
            record, payload, result);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveCompletedPlayerCampaign(object player,
    mapping holdings, string campaignId, mapping payload)
{
    mapping ret = 0;
    if (mappingp(payload["result"]) &&
        applyPlayerCampaignOutcome(player, holdings, campaignId, payload) &&
        player->saveDomainCampaignSnapshotForService())
    {
        ret = payload["result"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolvePlayerDomainCampaign(object player,
    mapping holdings, string attackerLocation, string campaignId)
{
    mapping ret = 0;
    mapping record = getCampaignDataAccess()->loadSharedCampaign(
        campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;

    if (playerCampaignResolutionIsAuthorized(player, holdings,
        attackerLocation, campaignId, record, payload))
    {
        if (record["status"] == "active" &&
            payload["phase"] == "orders")
        {
            ret = resolveActivePlayerCampaign(player, holdings, campaignId,
                record, payload);
        }
        else if (record["status"] == "completed" &&
            mappingp(payload["result"]))
        {
            ret = resolveCompletedPlayerCampaign(player, holdings,
                campaignId, payload);
        }
    }
    return ret;
}

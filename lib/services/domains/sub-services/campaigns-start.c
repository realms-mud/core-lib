//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/campaign-support.c";

/////////////////////////////////////////////////////////////////////////////
public nomask int playerCanCommandDomainForces(object player)
{
    string requiredResearch =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    int ret = objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping campaignDefenseUnitAtSegment(object player,
    mapping holdings, string location, string segment)
{
    mapping ret = 0;
    mapping sourceRoster =
        player->getDomainUnitRosterForService(location);
    mapping roster = player->getDomainUnitRoster(location);
    mapping npcCampaign = mappingp(sourceRoster) ?
        player->getActiveDomainCampaign(location) : 0;
    string *unitIds = sort_array(m_indices(roster), (: $1 < $2 :));

    if (!campaignLocksHolding(holdings, location) &&
        (!mappingp(npcCampaign) || npcCampaign["status"] != "orders"))
    {
        for (int index = 0;
            index < sizeof(unitIds) && !mappingp(ret); index++)
        {
            mapping unit = roster[unitIds[index]];
            if (campaignUnitIsValid(holdings, location, unit, "stationed"))
            {
                if (!stringp(segment) ||
                    campaignUnitCanDefendAtSegment(player, location, unit,
                        segment))
                {
                    ret = unit + ([]);
                    ret["unit id"] = unitIds[index];
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getCampaignDefenseUnit(object player,
    mapping holdings, string location)
{
    return campaignDefenseUnitAtSegment(player, holdings, location, 0);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCampaignStartIsValid(
    mapping holdings, string attackerLocation, string defenderLocation,
    string campaignId, mapping targetEdge,
    mapping attackerRoster, mapping defenderRoster, mapping attacker,
    mapping defender, mapping attackerNpcCampaign, object region)
{
    return member(holdings, attackerLocation) &&
        member(holdings, defenderLocation) &&
        attackerLocation != defenderLocation &&
        stringp(campaignId) && sizeof(campaignId) <= 160 &&
        mappingp(attackerRoster) && mappingp(attackerRoster["units"]) &&
        mappingp(defenderRoster) &&
        campaignUnitIsValid(holdings, attackerLocation, attacker,
            "stationed") &&
        !campaignHasPendingProjects(holdings, attackerLocation) &&
        !campaignHasPendingProjects(holdings, defenderLocation) &&
        (!mappingp(attackerNpcCampaign) ||
            attackerNpcCampaign["status"] != "orders") &&
        mappingp(defender) && mappingp(targetEdge) &&
        campaignEdgeIsTargetable(region, targetEdge) &&
        !campaignLocksHolding(holdings, attackerLocation) &&
        !campaignLocksHolding(holdings, defenderLocation);
}

/////////////////////////////////////////////////////////////////////////////
private nomask void rollbackPlayerCampaignStart(object player,
    mapping holdings, string attackerLocation, string defenderLocation,
    string campaignId, string deploymentId, mapping attackerRoster,
    object service, mapping created, mapping payload)
{
    m_delete(holdings[attackerLocation], "active domain campaign");
    m_delete(holdings[defenderLocation], "defending domain campaign");
    service->recallDomainUnit(attackerRoster,
        payload["attacker unit id"], deploymentId);
    catch(getCampaignDataAccess()->compareAndSwapSharedCampaign(
        campaignId, created["revision"], "cancelled",
        payload + ([ "phase": "cancelled" ])); nolog);
    player->saveDomainCampaignSnapshotForService();
}

/////////////////////////////////////////////////////////////////////////////
private nomask int savePlayerCampaignStart(object player, mapping holdings,
    string attackerLocation, string defenderLocation, string campaignId,
    string attackerUnitId, string deploymentId, mapping attacker,
    mapping defender, mapping targetEdge, mapping attackerRoster,
    object service)
{
    int ret = 0;
    mapping payload = ([
        "phase": "orders",
        "round": 1,
        "round id": campaignId + ":round:1",
        "attacker holding": attackerLocation,
        "defender holding": defenderLocation,
        "attacker unit": attacker + ([]),
        "attacker unit id": attackerUnitId,
        "defender unit": defender + ([]),
        "defender unit id": defender["unit id"],
        "attacker attack bonus": to_int(
            service->getOwnerCombatBonusForDomainUnit(player,
                attacker["troop type"], "attack") * 100.0) +
            to_int(service->getDomainUnitEquipmentCombatBonus(attacker,
                "attack") * 100.0),
        "defender defense bonus": to_int(
            service->getOwnerCombatBonusForDomainUnit(player,
                defender["troop type"], "defense") * 100.0) +
            to_int(service->getDomainUnitEquipmentCombatBonus(defender,
                "defense") * 100.0),
        "target edge": targetEdge + ([])
    ]);
    mapping created = 0;
    mixed failure = catch(created =
        getCampaignDataAccess()->createSharedCampaign(campaignId,
            "player:" + lower_case(player->RealName()),
            attackerLocation + "->" + defenderLocation,
            payload); nolog);

    if (!failure && mappingp(created) && created["id"] == campaignId)
    {
        holdings[attackerLocation]["active domain campaign"] = campaignId;
        holdings[defenderLocation]["defending domain campaign"] = campaignId;
        ret = player->saveDomainCampaignSnapshotForService();
        if (!ret)
        {
            rollbackPlayerCampaignStart(player, holdings, attackerLocation,
                defenderLocation, campaignId, deploymentId, attackerRoster,
                service, created, payload);
        }
    }
    else
    {
        service->recallDomainUnit(attackerRoster, attackerUnitId,
            deploymentId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping *getPlayerCampaignEdges(object player,
    string location)
{
    mapping *ret = ({});
    object region = player->getDomainRegion(location);
    string *segments = sort_array(region->getDomainSegmentKeys(),
        (: $1 < $2 :));
    string *directions = ({ "north", "east", "south", "west" });

    for (int segmentIndex = 0;
        segmentIndex < sizeof(segments); segmentIndex++)
    {
        string segment = segments[segmentIndex];
        object room = region->getEnvironment(segment);
        mapping exits = objectp(room) ?
            room->getExitDirections()["default"] : 0;

        for (int directionIndex = 0;
            directionIndex < sizeof(directions); directionIndex++)
        {
            string direction = directions[directionIndex];
            mapping exit = mappingp(exits) && member(exits, direction) ?
                exits[direction] : 0;
            mapping edge = mappingp(exit) && exit["region"] == region ?
                ([
                    "segment": segment,
                    "direction": direction,
                    "destination": exit["destination"]
                ]) : 0;
            if (mappingp(edge) &&
                campaignEdgeIsOpen(region, segment, direction,
                    exit["destination"]) &&
                !(function_exists("isCampaignBreachableEdge", region) &&
                    region->isCampaignBreachableEdge(edge)))
            {
                edge["edge action"] = "damage";
                ret += ({ edge });
            }
        }
    }
    if (function_exists("getCampaignBreachableEdges", region))
    {
        mapping *breachableEdges = region->getCampaignBreachableEdges();
        foreach (mapping edge in breachableEdges)
        {
            if (mappingp(edge) &&
                !campaignEdgeIsOpen(region, edge["segment"],
                    edge["direction"], edge["destination"]))
            {
                edge["edge action"] = "breach";
                ret += ({ edge });
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPlayerDomainCampaignTargets(object player,
    mapping holdings, string attackerLocation, string attackerUnitId)
{
    mapping ret = ([]);
    mapping attackerRoster =
        player->getDomainUnitRosterForService(attackerLocation);
    mapping attacker = mappingp(attackerRoster) &&
        mappingp(attackerRoster["units"]) &&
        member(attackerRoster["units"], attackerUnitId) ?
        attackerRoster["units"][attackerUnitId] : 0;
    mapping oldCampaign = mappingp(attackerRoster) ?
        player->getActiveDomainCampaign(attackerLocation) : 0;

    if (playerCanCommandDomainForces(player) &&
        member(holdings, attackerLocation) && mappingp(attacker) &&
        campaignUnitIsValid(holdings, attackerLocation, attacker,
            "stationed") &&
        !campaignLocksHolding(holdings, attackerLocation) &&
        !campaignHasPendingProjects(holdings, attackerLocation) &&
        (!mappingp(oldCampaign) || oldCampaign["status"] != "orders"))
    {
        foreach (string defenderLocation in player->getPlayerHoldingLocations())
        {
            if (defenderLocation != attackerLocation &&
                member(holdings, defenderLocation) &&
                !campaignHasPendingProjects(holdings, defenderLocation))
            {
                mapping defender = 0;
                object defenderRegion =
                    player->getDomainRegion(defenderLocation);
                mapping *allEdges = objectp(defenderRegion) ?
                    getPlayerCampaignEdges(player, defenderLocation) : ({});
                mapping *edges = ({});

                foreach (mapping edge in allEdges)
                {
                    mapping edgeDefender = campaignDefenseUnitAtSegment(
                        player, holdings, defenderLocation, edge["segment"]);

                    if (mappingp(edgeDefender))
                    {
                        edge["defender unit id"] =
                            edgeDefender["unit id"];
                        edges += ({ edge });
                        if (!mappingp(defender))
                        {
                            defender = edgeDefender;
                        }
                    }
                }

                if (mappingp(defender) && sizeof(edges))
                {
                    ret[defenderLocation] = ([
                        "attacker holding": attackerLocation,
                        "defender holding": defenderLocation,
                        "attacker unit id": attackerUnitId,
                        "defender unit id": defender["unit id"],
                        "target edge": edges[0] + ([]),
                        "target edges": edges + ({})
                    ]);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int startPlayerDomainCampaign(object player,
    mapping holdings, string attackerLocation, string defenderLocation,
    string attackerUnitId, string campaignId, mapping targetEdge)
{
    int ret = 0;
    object service = getService("domain");
    mapping attackerRoster =
        player->getDomainUnitRosterForService(attackerLocation);
    mapping defenderRoster =
        player->getDomainUnitRosterForService(defenderLocation);
    mapping attacker = mappingp(attackerRoster) &&
        mappingp(attackerRoster["units"]) &&
        member(attackerRoster["units"], attackerUnitId) ?
        attackerRoster["units"][attackerUnitId] : 0;
    mapping defender = mappingp(targetEdge) ?
        campaignDefenseUnitAtSegment(player, holdings, defenderLocation,
            targetEdge["segment"]) : 0;
    mapping attackerNpcCampaign = mappingp(attackerRoster) ?
        player->getActiveDomainCampaign(attackerLocation) : 0;
    object region = member(holdings, defenderLocation) ?
        player->getDomainRegion(defenderLocation) : 0;
    string deploymentId = stringp(campaignId) ?
        "campaign:" + campaignId : "";
    int defenderSelectionMatches = mappingp(defender) &&
        (!mappingp(targetEdge) ||
            !stringp(targetEdge["defender unit id"]) ||
            targetEdge["defender unit id"] == defender["unit id"]);
    int eligible = playerCanCommandDomainForces(player) &&
        defenderSelectionMatches &&
        playerCampaignStartIsValid(holdings, attackerLocation,
            defenderLocation, campaignId, targetEdge, attackerRoster,
            defenderRoster, attacker, defender, attackerNpcCampaign, region);

    if (eligible && objectp(service) && service->musterDomainUnit(
        attackerRoster, attackerUnitId, deploymentId))
    {
        ret = savePlayerCampaignStart(player, holdings, attackerLocation,
            defenderLocation, campaignId, attackerUnitId, deploymentId,
            attacker, defender, targetEdge, attackerRoster, service);
    }
    return ret;
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/units.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCanCommandDomainForces(object player)
{
    string requiredResearch =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    int ret = !objectp(player) ||
        (function_exists("canApplyResearchBonus", player) &&
            player->canApplyResearchBonus(requiredResearch));
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCampaignLocksHolding(object player,
    string location)
{
    int ret = 0;
    mapping holdings;

    if (objectp(player) && stringp(location))
    {
        holdings = player->getDomainHoldingsForService();
        if (mappingp(holdings) && member(holdings, location) &&
            mappingp(holdings[location]))
        {
            ret = stringp(holdings[location]["active domain campaign"]) ||
                stringp(holdings[location]["defending domain campaign"]) ||
                stringp(holdings[location]["active npc enclave campaign"]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *npcCampaignParticipants(mapping roster,
    string *eligibleUnits)
{
    string *unitIds = sort_array(m_indices(roster["units"]),
        (: $1 > $2 :));
    string *ret = ({});

    foreach (string unitId in unitIds)
    {
        mapping unit = roster["units"][unitId];
        if (mappingp(unit) && unit["status"] == "stationed" &&
            (!member(unit, "provider active") ||
                unit["provider active"]) &&
            (!pointerp(eligibleUnits) ||
                member(eligibleUnits, unitId) >= 0) &&
            validSectionReference(unit["station"]) && sizeof(ret) < 3)
        {
            ret += ({ unitId });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int createNpcDomainCampaign(mapping roster, string campaignId,
    string *participants)
{
    int ret = sizeof(participants) > 0;
    if (ret)
    {
        foreach (string unitId in participants)
        {
            musterDomainUnit(roster, unitId, campaignId);
        }
        roster["campaigns"][campaignId] = ([
            "id": campaignId,
            "type": "npc",
            "status": "orders",
            "objective": "clear the raider blockade",
            "enemy strength": 24,
            "enemy force": 12,
            "round": 1,
            "round id": campaignId + ":round:1",
            "participating units": participants,
            "orders": ([]),
            "result": 0
        ]);
        roster["active campaign"] = campaignId;
        roster["revision"]++;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int startNpcDomainCampaign(mapping roster,
    string campaignId, string *eligibleUnits, object player,
    string location)
{
    int ret = 0;
    if (playerCanCommandDomainForces(player) &&
        !playerCampaignLocksHolding(player, location) &&
        mappingp(roster) && mappingp(roster["units"]) &&
        stringp(campaignId) && sizeof(campaignId) <= 160 &&
        (!mappingp(roster["campaigns"]) ||
            !member(roster["campaigns"], campaignId)))
    {
        if (!mappingp(roster["campaigns"]))
        {
            roster["campaigns"] = ([]);
        }
        mapping active = getActiveDomainCampaign(roster);
        if (!mappingp(active) || active["status"] == "resolved")
        {
            string *participants = npcCampaignParticipants(roster,
                eligibleUnits);
            ret = createNpcDomainCampaign(roster, campaignId, participants);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int commitNpcDomainCampaignOrder(mapping roster,
    string campaignId, string unitId, string order, object player,
    string location)
{
    int ret = 0;
    mapping campaign = mappingp(roster) &&
        mappingp(roster["campaigns"]) &&
        stringp(campaignId) && member(roster["campaigns"], campaignId) ?
        roster["campaigns"][campaignId] : 0;

    if (!playerCampaignLocksHolding(player, location) &&
        mappingp(campaign) && campaign["status"] == "orders" &&
        roster["active campaign"] == campaignId &&
        mappingp(campaign["orders"]) &&
        pointerp(campaign["participating units"]) &&
        stringp(unitId) && sizeof(unitId) &&
        member(campaign["participating units"], unitId) >= 0 &&
        stringp(order) &&
        member(({ "attack", "guard", "retreat" }), order) >= 0 &&
        !member(campaign["orders"], unitId) &&
        mappingp(roster["units"]) && member(roster["units"], unitId))
    {
        mapping unit = roster["units"][unitId];
        if (mappingp(unit) && unit["status"] == "mustered" &&
            unit["deployment"] == campaignId)
        {
            campaign["orders"][unitId] = order;
            roster["revision"]++;
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping evaluateNpcCampaignOrders(mapping roster,
    mapping campaign, string campaignId)
{
    mapping ret = ([
        "complete": 1,
        "attack power": 0,
        "defense power": 0,
        "retreated units": ({})
    ]);
    object service = getService("domain");

    foreach (string unitId in campaign["participating units"])
    {
        mapping unit = roster["units"][unitId];
        mapping blueprint = mappingp(unit) &&
            stringp(unit["troop type"]) ?
            getTroopBlueprint(unit["troop type"]) : 0;
        ret["complete"] &&= mappingp(unit) &&
            unit["status"] == "mustered" &&
            unit["deployment"] == campaignId &&
            intp(unit["strength"]) &&
            member(campaign["orders"], unitId) &&
            member(({ "attack", "guard", "retreat" }),
                campaign["orders"][unitId]) >= 0 &&
            mappingp(blueprint);
        if (ret["complete"] &&
            campaign["orders"][unitId] == "attack")
        {
            ret["attack power"] += to_int(unit["strength"] *
                blueprint["ground attack"] *
                (1.0 + (objectp(service) ?
                    service->getDomainUnitEquipmentCombatBonus(unit,
                        "attack") : 0.0)) / 100.0);
        }
        else if (ret["complete"] &&
            campaign["orders"][unitId] == "guard")
        {
            ret["defense power"] += to_int(unit["strength"] *
                blueprint["defense"] *
                (1.0 + (objectp(service) ?
                    service->getDomainUnitEquipmentCombatBonus(unit,
                        "defense") : 0.0)) / 100.0);
        }
        else if (ret["complete"] &&
            campaign["orders"][unitId] == "retreat")
        {
            ret["retreated units"] += ({ unitId });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int npcCampaignUnitIsLost(mapping campaign, string unitId,
    int attackPower, int defensePower, int objectiveSecured,
    int isEnclaveCampaign)
{
    return campaign["orders"][unitId] != "retreat" &&
        ((campaign["orders"][unitId] == "attack" &&
        attackPower < campaign["enemy strength"] +
            (isEnclaveCampaign ? 0 : 12)) ||
        (campaign["orders"][unitId] == "guard" &&
        !objectiveSecured && defensePower < 20));
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping applyNpcCampaignUnitOutcomes(mapping roster,
    mapping campaign, mapping orders, int objectiveSecured,
    int isEnclaveCampaign)
{
    mapping ret = ([
        "casualties": ([]),
        "next participants": ({})
    ]);
    foreach (string unitId in campaign["participating units"])
    {
        mapping unit = roster["units"][unitId];
        int lost = npcCampaignUnitIsLost(campaign, unitId,
            orders["attack power"], orders["defense power"],
            objectiveSecured, isEnclaveCampaign);
        int providerActive = !member(unit, "provider active") ||
            unit["provider active"];
        int canReturn = providerActive &&
            validSectionReference(unit["return station"]);

        if (lost)
        {
            ret["casualties"][unitId] = lost;
        }
        unit["strength"] -= lost;
        if (isEnclaveCampaign && !objectiveSecured &&
            unit["strength"] > 0 &&
            campaign["orders"][unitId] != "retreat")
        {
            ret["next participants"] += ({ unitId });
        }
        else
        {
            unit["station"] = canReturn ?
                copySectionReference(unit["return station"]) : 0;
            unit["return station"] = 0;
            unit["deployment"] = 0;
            unit["status"] = unit["strength"] > 0 ?
                (canReturn ? "stationed" : "unavailable") : "destroyed";
            if (unit["status"] == "destroyed")
            {
                unit["station"] = 0;
            }
        }
        roster["revision"]++;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping accumulateNpcCampaignCasualties(mapping previous,
    mapping casualties)
{
    mapping ret = mappingp(previous["casualties"]) ?
        previous["casualties"] + ([]) : ([]);
    foreach (string unitId, int lost in casualties)
    {
        ret[unitId] = to_int(ret[unitId]) + lost;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping createNpcEnclaveRoundResult(mapping previous,
    mapping campaign, mapping orders, mapping outcomes,
    int objectiveSecured, int remainingEnemyForce,
    int roundEnemyCasualties)
{
    mapping totalCasualties = accumulateNpcCampaignCasualties(previous,
        outcomes["casualties"]);
    string *totalRetreated =
        pointerp(previous["retreated units"]) ?
        previous["retreated units"] + orders["retreated units"] :
        orders["retreated units"];
    int complete = objectiveSecured ||
        !sizeof(outcomes["next participants"]);
    mapping ret = ([
        "success": objectiveSecured,
        "objective": objectiveSecured ?
            "The Raider Frontier Enclave palisade is breached." :
            (sizeof(outcomes["next participants"]) ?
                sprintf("The raiders still hold; %d defenders remain.",
                    remainingEnemyForce) :
                "The expedition can no longer continue."),
        "attack power": orders["attack power"],
        "defense power": orders["defense power"],
        "enemy casualties": to_int(previous["enemy casualties"]) +
            roundEnemyCasualties,
        "round enemy casualties": roundEnemyCasualties,
        "remaining enemy force": remainingEnemyForce,
        "casualties": totalCasualties,
        "round casualties": outcomes["casualties"],
        "retreated units": totalRetreated,
        "round retreated units": orders["retreated units"],
        "round": campaign["round"],
        "campaign complete": complete
    ]);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping finishNpcEnclaveCampaignRound(mapping roster,
    mapping campaign, string campaignId, string roundId, mapping orders,
    mapping outcomes, int objectiveSecured, int remainingEnemyForce,
    int roundEnemyCasualties)
{
    mapping previous = mappingp(campaign["result"]) ?
        campaign["result"] : ([]);
    int complete = objectiveSecured ||
        !sizeof(outcomes["next participants"]);
    mapping ret = createNpcEnclaveRoundResult(previous, campaign, orders,
        outcomes, objectiveSecured, remainingEnemyForce,
        roundEnemyCasualties);
    campaign["enemy force"] = remainingEnemyForce;
    campaign["enemy strength"] = max(({ 1, remainingEnemyForce }));
    campaign["last round id"] = roundId;
    campaign["last round result"] = copyCampaignResult(ret);
    campaign["result"] = copyCampaignResult(ret);
    if (complete)
    {
        campaign["status"] = "resolved";
        campaign["resolved at"] = time();
    }
    else
    {
        campaign["participating units"] = outcomes["next participants"];
        campaign["orders"] = ([]);
        campaign["round"]++;
        campaign["round id"] = sprintf("%s:round:%d", campaignId,
            campaign["round"]);
    }
    roster["revision"]++;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping finishNpcCampaignRound(mapping roster,
    mapping campaign, mapping orders, mapping outcomes,
    int objectiveSecured)
{
    mapping ret = ([
        "success": objectiveSecured,
        "objective": objectiveSecured ?
            "The raider blockade is cleared." :
            "The raider blockade holds.",
        "attack power": orders["attack power"],
        "defense power": orders["defense power"],
        "enemy casualties": min(({ orders["attack power"] / 6,
            campaign["enemy force"] })),
        "casualties": outcomes["casualties"],
        "retreated units": orders["retreated units"]
    ]);
    campaign["status"] = "resolved";
    campaign["resolved at"] = time();
    campaign["result"] = ret + ([]);
    campaign["result"]["casualties"] = outcomes["casualties"] + ([]);
    roster["revision"]++;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveNpcCampaignRound(mapping roster,
    mapping campaign, string campaignId, string roundId,
    int isEnclaveCampaign, mapping orders)
{
    mapping ret = 0;
    if (orders["complete"])
    {
        int objectiveSecured =
            orders["attack power"] >= campaign["enemy strength"];
        int roundEnemyCasualties = 0;
        int remainingEnemyForce = 0;
        if (isEnclaveCampaign)
        {
            roundEnemyCasualties = min(({ campaign["enemy force"],
                orders["attack power"] / 6 }));
            remainingEnemyForce =
                campaign["enemy force"] - roundEnemyCasualties;
            objectiveSecured = remainingEnemyForce <= 0;
        }
        mapping outcomes = applyNpcCampaignUnitOutcomes(roster, campaign,
            orders, objectiveSecured, isEnclaveCampaign);
        ret = isEnclaveCampaign ?
            finishNpcEnclaveCampaignRound(roster, campaign, campaignId,
                roundId, orders, outcomes, objectiveSecured,
                remainingEnemyForce, roundEnemyCasualties) :
            finishNpcCampaignRound(roster, campaign, orders, outcomes,
                objectiveSecured);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs mapping resolveNpcDomainCampaignRound(mapping roster,
    string campaignId, string roundId, int isEnclaveCampaign,
    object player, string location)
{
    mapping ret = 0;
    int locked = playerCampaignLocksHolding(player, location);
    mapping campaign = mappingp(roster) &&
        mappingp(roster["campaigns"]) &&
        stringp(campaignId) && member(roster["campaigns"], campaignId) ?
        roster["campaigns"][campaignId] : 0;

    if (!locked && mappingp(campaign) && isEnclaveCampaign &&
        stringp(roundId) && campaign["last round id"] == roundId &&
        mappingp(campaign["last round result"]))
    {
        ret = copyCampaignResult(campaign["last round result"]);
    }
    else if (!locked && mappingp(campaign) && stringp(roundId) &&
        campaign["status"] == "resolved" &&
        campaign["round id"] == roundId && mappingp(campaign["result"]))
    {
        ret = copyCampaignResult(campaign["result"]);
    }
    else if (!locked && mappingp(campaign) && stringp(roundId) &&
        campaign["status"] == "orders" &&
        roster["active campaign"] == campaignId &&
        campaign["round id"] == roundId &&
        mappingp(campaign["orders"]) &&
        pointerp(campaign["participating units"]) &&
        mappingp(roster["units"]))
    {
        mapping orders = evaluateNpcCampaignOrders(roster, campaign,
            campaignId);
        ret = resolveNpcCampaignRound(roster, campaign, campaignId,
            roundId, isEnclaveCampaign, orders);
    }
    return ret;
}

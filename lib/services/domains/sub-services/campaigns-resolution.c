//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/campaigns-outcomes.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCampaignIsLocallyActive(mapping holdings,
    string attackerLocation, string campaignId, mapping payload,
    mapping record)
{
    int active = mappingp(holdings) &&
        stringp(attackerLocation) && stringp(campaignId) &&
        member(holdings, attackerLocation) &&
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
        mappingp(holdings) && stringp(attackerLocation) &&
        stringp(campaignId) &&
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
    mapping edge = payload["target edge"];
    int attackerAttackBonus =
        intp(payload["attacker attack bonus"]) ?
        payload["attacker attack bonus"] :
        (objectp(service) ?
            to_int(service->getOwnerCombatBonusForDomainUnit(player,
                attackerRecord["troop type"], "attack") * 100.0) : 0);
    int defenderDefenseBonus =
        intp(payload["defender defense bonus"]) ?
        payload["defender defense bonus"] :
        (objectp(service) ?
            to_int(service->getOwnerCombatBonusForDomainUnit(player,
                defenderRecord["troop type"], "defense") * 100.0) : 0);
    int attackerCommanderBonus = objectp(service) &&
        mappingp(attacker) && mappingp(attackerRecord) &&
        attacker["commander id"] == attackerRecord["commander id"] ?
        to_int(service->getDomainUnitCommanderBonusForPlayer(player,
            attackerLocation, attacker, "attack") * 100.0) : 0;
    int defenderCommanderBonus = objectp(service) &&
        mappingp(defender) && mappingp(defenderRecord) &&
        defender["commander id"] == defenderRecord["commander id"] ?
        to_int(service->getDomainUnitCommanderBonusForPlayer(player,
            defenderLocation, defender, "defense") * 100.0) : 0;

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
        "attacker attack bonus": attackerAttackBonus +
            attackerCommanderBonus,
        "defender defense bonus": defenderDefenseBonus +
            defenderCommanderBonus,
        "attacker commander bonus": attackerCommanderBonus,
        "defender commander bonus": defenderCommanderBonus,
        "attacker blueprint": mappingp(attackerRecord) &&
            objectp(service) ?
            service->getTroopBlueprint(attackerRecord["troop type"]) : 0,
        "defender blueprint": mappingp(defenderRecord) &&
            objectp(service) ?
            service->getTroopBlueprint(defenderRecord["troop type"]) : 0,
        "defender region": player->getDomainRegion(defenderLocation),
        "fixed emplacement defense": objectp(service) &&
            mappingp(edge) ?
            service->getFixedEmplacementDefenseForPlayer(player,
                defenderLocation, edge["segment"]) : 0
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
        attacker["commander id"] == attackerRecord["commander id"] &&
        defender["strength"] == defenderRecord["strength"] &&
        defender["troop type"] == defenderRecord["troop type"] &&
        sameCampaignProvider(defender["home provider"],
            defenderRecord["home provider"]) &&
        sameCampaignProvider(defender["station"],
            defenderRecord["station"]) &&
        defender["commander id"] == defenderRecord["commander id"] &&
        campaignEdgeIsTargetable(context["defender region"], edge);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping calculatePlayerCampaignResult(string campaignId,
    mapping payload, mapping context)
{
    mapping attacker = context["attacker"];
    mapping defender = context["defender"];
    mapping attackerBlueprint = context["attacker blueprint"];
    mapping defenderBlueprint = context["defender blueprint"];
    string attackerId = context["attacker id"];
    string defenderId = context["defender id"];
    int attackerAttackBonus = intp(context["attacker attack bonus"]) ?
        context["attacker attack bonus"] : 0;
    int defenderDefenseBonus = intp(context["defender defense bonus"]) ?
        context["defender defense bonus"] : 0;
    int fixedEmplacementDefense =
        intp(context["fixed emplacement defense"]) ?
        context["fixed emplacement defense"] : 0;
    mapping ret = ([]);

    if (payload["order"] == "withdraw")
    {
        ret = ([
            "order": "withdraw",
            "success": 0,
            "breach": 0,
            "round id": playerCampaignRoundId(campaignId, payload),
            "round": payload["round"],
            "campaign complete": 1,
            "objective": "The force withdraws before the assault.",
            "attack power": 0,
            "defense power": 0,
            "fixed emplacement defense": fixedEmplacementDefense,
            "target edge": payload["target edge"],
            "attacker casualties": ([ attackerId: 0 ]),
            "defender casualties": ([ defenderId: 0 ])
        ]);
    }
    else if (payload["order"] == "assault")
    {
        mapping edge = payload["target edge"];
        string edgeAction = stringp(edge["edge action"]) ?
            edge["edge action"] : "damage";
        int attackPower = to_int(attacker["strength"] *
            attackerBlueprint["ground attack"] *
            (100.0 + attackerAttackBonus) / 100.0);
        int defensePower = to_int(defender["strength"] *
            defenderBlueprint["defense"] *
            (100.0 + defenderDefenseBonus) / 100.0) +
            fixedEmplacementDefense;
        int breach = attackPower > defensePower;

        ret = ([
            "order": "assault",
            "success": breach,
            "breach": breach,
            "round id": playerCampaignRoundId(campaignId, payload),
            "round": intp(payload["round"]) ? payload["round"] : 1,
            "campaign complete": breach ||
                attacker["strength"] <=
                    min(({ attacker["strength"], 1 + !breach })) ||
                defender["strength"] <= min(({ defender["strength"], 1 })),
            "edge action": edgeAction,
            "objective": breach ?
                (edgeAction == "breach" ?
                    "The assault opens the designated gate." :
                    "The assault closes the mapped edge.") :
                (attacker["strength"] <=
                    min(({ attacker["strength"], 1 + !breach })) ?
                    "The attacking force is destroyed." :
                    (defender["strength"] <=
                        min(({ defender["strength"], 1 })) ?
                        "The defending force is destroyed." :
                        "The defenders hold the mapped edge.")),
            "attack power": attackPower,
            "defense power": defensePower,
            "attacker attack bonus": attackerAttackBonus,
            "defender defense bonus": defenderDefenseBonus,
            "attacker commander bonus":
                intp(context["attacker commander bonus"]) ?
                    context["attacker commander bonus"] : 0,
            "defender commander bonus":
                intp(context["defender commander bonus"]) ?
                    context["defender commander bonus"] : 0,
            "fixed emplacement defense": fixedEmplacementDefense,
            "target edge": payload["target edge"],
            "attacker holding": context["attacker location"],
            "defender holding": context["defender location"],
            "attacker unit id": attackerId,
            "defender unit id": defenderId,
            "attacker unit": attacker + ([]),
            "defender unit": defender + ([]),
            "attacker casualties": ([ attackerId:
                min(({ attacker["strength"], 1 + !breach })) ]),
            "defender casualties": ([ defenderId:
                min(({ defender["strength"], 1 })) ])
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping playerCampaignResolvedPayload(string campaignId,
    mapping payload, mapping result)
{
    string roundId = playerCampaignRoundId(campaignId, payload);
    mapping results = mappingp(payload["round results"]) ?
        payload["round results"] + ([]) : ([]);
    results[roundId] = result + ([]);
    return payload + ([
        "phase": "resolved",
        "round id": roundId,
        "round results": results,
        "last round id": roundId,
        "last round result": result + ([]),
        "result": result + ([])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCampaignOrdersAreReady(mapping payload)
{
    int ret = mappingp(payload) &&
        member(({ "assault", "withdraw" }), payload["order"]) >= 0;

    if (ret && payload["order"] == "assault")
    {
        ret = payload["defender order"] == "hold";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping persistPlayerCampaignResolution(object player,
    mapping holdings, string campaignId, mapping record,
    mapping payload, mapping result)
{
    mapping ret = 0;
    mapping persistedPayload = playerCampaignResolvedPayload(campaignId,
        payload, result);
    mapping updated = mappingp(persistedPayload) ?
        commitCampaignOutcome(player, holdings, campaignId,
            record["revision"], persistedPayload) : 0;

    if (mappingp(updated))
    {
        ret = result;
        if (result["campaign complete"] &&
            !settlePlayerCampaignCommanderPostings(player, payload))
        {
            ret = 0;
        }
    }
    else
    {
        mapping refreshed = getCampaignDataAccess()->loadSharedCampaign(
            campaignId);
        if (mappingp(refreshed) && mappingp(refreshed["payload"]) &&
            refreshed["payload"]["last round id"] ==
                result["round id"] &&
            mappingp(refreshed["payload"]["last round result"]) &&
            applyPlayerCampaignOutcome(player, holdings, campaignId,
                payload + ([
                    "result": refreshed["payload"]["last round result"]
                ])) &&
            settlePlayerCampaignCommanderPostings(player,
                payload + ([
                    "result": refreshed["payload"]["last round result"]
                ])) &&
            player->saveDomainCampaignSnapshotForService())
        {
            ret = refreshed["payload"]["last round result"];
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
    if (playerCampaignOrdersAreReady(payload) &&
        playerCampaignCombatContextIsValid(holdings, campaignId, payload,
            context))
    {
        mapping result = calculatePlayerCampaignResult(campaignId, payload,
            context);
        ret = persistPlayerCampaignResolution(player, holdings, campaignId,
            record, payload, result);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int commitPlayerDomainCampaignDefenseOrder(object player,
    mapping holdings, string defenderLocation, string campaignId,
    string order, string roundId)
{
    int ret = 0;
    mapping record = getCampaignDataAccess()->loadSharedCampaign(
        campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;
    string attackerLocation = mappingp(payload) ?
        payload["attacker holding"] : 0;

    if (objectp(player) && order == "hold" &&
        mappingp(payload) &&
        payload["defender holding"] == defenderLocation &&
        payload["order"] == "assault" &&
        (!stringp(roundId) ||
            playerCampaignRoundId(campaignId, payload) == roundId) &&
        playerCampaignResolutionIsAuthorized(player, holdings,
            attackerLocation, campaignId, record, payload) &&
        record["status"] == "active" && payload["phase"] == "orders" &&
        !member(payload, "defender order"))
    {
        mapping updated = 0;
        mixed failure = catch(updated =
            getCampaignDataAccess()->compareAndSwapSharedCampaign(
                campaignId, record["revision"], "active",
                payload + ([
                    "defender order": order,
                    "defender ready by":
                        "player:" + lower_case(player->RealName()),
                    "defender ready at": time()
                ])); nolog);

        ret = !failure && mappingp(updated) &&
            mappingp(updated["payload"]) &&
            updated["payload"]["defender order"] == order;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int commitPlayerDomainCampaignOrder(object player,
    mapping holdings, string attackerLocation, string campaignId,
    string order, string roundId)
{
    int ret = 0;
    mapping record = getCampaignDataAccess()->loadSharedCampaign(
        campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;

    if (member(({ "assault", "withdraw" }), order) >= 0 &&
        (!stringp(roundId) ||
            playerCampaignRoundId(campaignId, payload) == roundId) &&
        playerCampaignResolutionIsAuthorized(player, holdings,
            attackerLocation, campaignId, record, payload) &&
        record["status"] == "active" && payload["phase"] == "orders" &&
        !member(payload, "order"))
    {
        mapping updated = 0;
        mixed failure = catch(updated =
            getCampaignDataAccess()->compareAndSwapSharedCampaign(
                campaignId, record["revision"], "active",
                payload + ([
                    "order": order,
                    "order committed by":
                        "player:" + lower_case(player->RealName()),
                    "order committed at": time()
                ])); nolog);

        ret = !failure && mappingp(updated) &&
            mappingp(updated["payload"]) &&
            updated["payload"]["order"] == order;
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
        settlePlayerCampaignCommanderPostings(player, payload) &&
        player->saveDomainCampaignSnapshotForService())
    {
        ret = payload["result"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs mapping resolvePlayerDomainCampaign(object player,
    mapping holdings, string attackerLocation, string campaignId,
    string requestedRoundId)
{
    mapping ret = 0;
    mapping record = getCampaignDataAccess()->loadSharedCampaign(
        campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;

    if (playerCampaignResolutionIsAuthorized(player, holdings,
        attackerLocation, campaignId, record, payload))
    {
        string currentRoundId = playerCampaignRoundId(campaignId, payload);
        string roundId = stringp(requestedRoundId) ?
            requestedRoundId : currentRoundId;
        mapping roundResults = mappingp(payload["round results"]) ?
            payload["round results"] : ([]);

        if (record["status"] == "completed" &&
            roundId == currentRoundId && mappingp(payload["result"]))
        {
            ret = resolveCompletedPlayerCampaign(player, holdings,
                campaignId, payload);
        }
        else if (mappingp(roundResults[roundId]))
        {
            ret = roundResults[roundId];
        }
        else if (record["status"] == "active" &&
            payload["phase"] == "orders" &&
            roundId == currentRoundId &&
            playerCampaignOrdersAreReady(payload))
        {
            ret = resolveActivePlayerCampaign(player, holdings, campaignId,
                record, payload);
        }
    }
    return ret;
}

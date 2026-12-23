//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/campaign-support.c";

/////////////////////////////////////////////////////////////////////////////
protected nomask string playerCampaignRoundId(string campaignId,
    mapping payload)
{
    string ret = 0;
    if (mappingp(payload) && stringp(payload["round id"]))
    {
        ret = payload["round id"];
    }
    else
    {
        ret = campaignId + ":round:1";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string playerCampaignOutcomeId(string campaignId,
    mapping payload)
{
    string ret = 0;
    if (mappingp(payload) && stringp(payload["round id"]))
    {
        ret = payload["round id"];
    }
    else if (mappingp(payload) && mappingp(payload["result"]) &&
        stringp(payload["result"]["round id"]))
    {
        ret = payload["result"]["round id"];
    }
    else
    {
        ret = campaignId;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyCampaignSnapshotValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key in m_indices(value))
        {
            ret[key] = copyCampaignSnapshotValue(value[key]);
        }
    }
    else if (pointerp(value))
    {
        ret = ({});
        foreach (mixed entry in value)
        {
            ret += ({ copyCampaignSnapshotValue(entry) });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreCampaignOutcomeSnapshot(object player,
    mapping holdings, string attackerLocation, string defenderLocation,
    mapping attackerSnapshot, mapping defenderSnapshot, mapping payload)
{
    holdings[attackerLocation] = attackerSnapshot;
    holdings[defenderLocation] = defenderSnapshot;

    if (mappingp(payload["result"]) && payload["result"]["breach"])
    {
        object region = player->getDomainRegion(defenderLocation);
        if (objectp(region) && mappingp(payload["target edge"]))
        {
            int isGateBreach =
                payload["target edge"]["edge action"] == "breach";
            catch(region->setDomainEdge(
                payload["target edge"]["segment"],
                payload["target edge"]["direction"], !isGateBreach); nolog);
        }
    }

    player->setDomainRegionRevisionForService(attackerLocation,
        to_int(holdings[attackerLocation]["topology revision"]));
    player->setDomainRegionRevisionForService(defenderLocation,
        to_int(holdings[defenderLocation]["topology revision"]));
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyCampaignEdgeDamage(object player,
    mapping holdings, string location, mapping edge)
{
    int ret = 0;
    object region = member(holdings, location) ?
        player->getDomainRegion(location) : 0;

    if (campaignEdgeIsTargetable(region, edge) &&
        edge["edge action"] != "breach")
    {
        mixed failure = catch(region->setDomainEdge(edge["segment"],
            edge["direction"], 0); nolog);
        if (!failure)
        {
            if (!mappingp(holdings[location]["campaign damaged edges"]))
            {
                holdings[location]["campaign damaged edges"] = ([]);
            }
            string edgeId = edge["segment"] + ":" + edge["direction"];
            if (!member(holdings[location]["campaign damaged edges"],
                edgeId))
            {
                holdings[location]["campaign damaged edges"][edgeId] =
                    edge + ([]);
                holdings[location]["topology revision"] =
                    to_int(holdings[location]["topology revision"]) + 1;
            }
            player->setDomainRegionRevisionForService(location,
                to_int(holdings[location]["topology revision"]));
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyCampaignEdgeBreach(object player,
    mapping holdings, string location, mapping edge)
{
    int ret = 0;
    object region = member(holdings, location) ?
        player->getDomainRegion(location) : 0;

    if (campaignEdgeIsTargetable(region, edge) &&
        edge["edge action"] == "breach")
    {
        mixed failure = catch(region->setDomainEdge(edge["segment"],
            edge["direction"], 1); nolog);
        if (!failure)
        {
            if (!mappingp(holdings[location]["campaign breached edges"]))
            {
                holdings[location]["campaign breached edges"] = ([]);
            }
            string edgeId = edge["segment"] + ":" + edge["direction"];
            if (!member(holdings[location]["campaign breached edges"],
                edgeId))
            {
                holdings[location]["campaign breached edges"][edgeId] =
                    edge + ([]);
                holdings[location]["topology revision"] =
                    to_int(holdings[location]["topology revision"]) + 1;
            }
            player->setDomainRegionRevisionForService(location,
                to_int(holdings[location]["topology revision"]));
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping playerCampaignOutcomeContext(object player,
    mapping holdings, mapping payload)
{
    string attackerLocation = payload["attacker holding"];
    string defenderLocation = payload["defender holding"];
    mapping attackerRoster = member(holdings, attackerLocation) ?
        player->getDomainUnitRosterForService(attackerLocation) : 0;
    mapping defenderRoster = member(holdings, defenderLocation) ?
        player->getDomainUnitRosterForService(defenderLocation) : 0;

    return ([
        "attacker location": attackerLocation,
        "defender location": defenderLocation,
        "attacker id": payload["attacker unit id"],
        "defender id": payload["defender unit id"],
        "attacker roster": attackerRoster,
        "defender roster": defenderRoster,
        "attacker": mappingp(attackerRoster) &&
            mappingp(attackerRoster["units"]) &&
            member(attackerRoster["units"], payload["attacker unit id"]) ?
            attackerRoster["units"][payload["attacker unit id"]] : 0,
        "defender": mappingp(defenderRoster) &&
            mappingp(defenderRoster["units"]) &&
            member(defenderRoster["units"], payload["defender unit id"]) ?
            defenderRoster["units"][payload["defender unit id"]] : 0,
        "attacker applied": member(holdings, attackerLocation) &&
            mappingp(holdings[attackerLocation]["applied campaigns"]) ?
            holdings[attackerLocation]["applied campaigns"] : ([]),
        "defender applied": member(holdings, defenderLocation) &&
            mappingp(holdings[defenderLocation]["applied campaigns"]) ?
            holdings[defenderLocation]["applied campaigns"] : ([])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignOutcomeUnitsMatch(mapping context,
    mapping payload, string campaignId)
{
    mapping attacker = context["attacker"];
    mapping defender = context["defender"];
    string appliedId = playerCampaignOutcomeId(campaignId, payload);
    int attackerDone = member(context["attacker applied"], appliedId);
    int defenderDone = member(context["defender applied"], appliedId);
    int ret = mappingp(attacker) && mappingp(defender);

    if (ret && !attackerDone)
    {
        ret = attacker["status"] == "mustered" &&
            attacker["deployment"] == "campaign:" + campaignId &&
            attacker["strength"] ==
                payload["attacker unit"]["strength"] &&
            attacker["troop type"] ==
                payload["attacker unit"]["troop type"] &&
            sameCampaignProvider(attacker["home provider"],
                payload["attacker unit"]["home provider"]) &&
            sameCampaignProvider(attacker["return station"],
                payload["attacker unit"]["return station"]);
    }
    if (ret && !defenderDone)
    {
        ret = defender["status"] == "stationed" &&
            defender["strength"] == payload["defender unit"]["strength"] &&
            sameCampaignProvider(defender["home provider"],
                payload["defender unit"]["home provider"]) &&
            sameCampaignProvider(defender["station"],
                payload["defender unit"]["station"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void applyAttackerCampaignResult(mapping holdings,
    string campaignId, mapping payload, mapping context)
{
    string location = context["attacker location"];
    string unitId = context["attacker id"];
    string roundId = playerCampaignOutcomeId(campaignId, payload);
    mapping attacker = context["attacker"];
    mapping applied = context["attacker applied"];

    if (!member(applied, roundId))
    {
        int lost = payload["result"]["attacker casualties"][unitId];
        attacker["strength"] = max(({ 0, attacker["strength"] - lost }));
        if (!member(payload["result"], "campaign complete") ||
            payload["result"]["campaign complete"])
        {
            object service = getService("domain");
            int providerActive =
                (!member(attacker, "provider active") ||
                    attacker["provider active"]) &&
                objectp(service) &&
                service->isCommittedDomainUnitProvider(holdings, location,
                    attacker["return station"]);
            attacker["station"] = providerActive ?
                attacker["return station"] + ([]) : 0;
            attacker["return station"] = 0;
            attacker["deployment"] = 0;
            attacker["status"] = attacker["strength"] > 0 ?
                (providerActive ? "stationed" : "unavailable") :
                "destroyed";
            if (attacker["status"] == "destroyed")
            {
                attacker["station"] = 0;
            }
        }
        context["attacker roster"]["revision"]++;
        if (!mappingp(holdings[location]["applied campaigns"]))
        {
            holdings[location]["applied campaigns"] = ([]);
        }
        holdings[location]["applied campaigns"][roundId] = 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void applyDefenderCampaignResult(object player,
    mapping holdings, string campaignId, mapping payload, mapping context)
{
    string location = context["defender location"];
    string unitId = context["defender id"];
    string roundId = playerCampaignOutcomeId(campaignId, payload);
    mapping defender = context["defender"];

    if (!member(context["defender applied"], roundId))
    {
        int lost = payload["result"]["defender casualties"][unitId];
        defender["strength"] = max(({ 0, defender["strength"] - lost }));
        if (defender["strength"] <= 0)
        {
            defender["status"] = "destroyed";
            defender["station"] = 0;
        }
        if (payload["result"]["breach"])
        {
            object service = getService("domain");
            if (objectp(service))
            {
                service->damageFixedEmplacementsAtSegment(player, holdings,
                    location, payload["target edge"]["segment"], 25);
                service->damageDomainStructuresAtSegment(player, holdings,
                    location, payload["target edge"]["segment"], 25);
            }
        }
        context["defender roster"]["revision"]++;
        if (!mappingp(holdings[location]["applied campaigns"]))
        {
            holdings[location]["applied campaigns"] = ([]);
        }
        holdings[location]["applied campaigns"][roundId] = 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void recordPlayerCampaignOutcome(mapping holdings,
    string campaignId, mapping context)
{
    string attackerLocation = context["attacker location"];
    string defenderLocation = context["defender location"];

    holdings[attackerLocation]["last domain campaign"] = campaignId;
    holdings[defenderLocation]["last defending campaign"] = campaignId;
    m_delete(holdings[attackerLocation], "active domain campaign");
    m_delete(holdings[defenderLocation], "defending domain campaign");
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignOutcomeApplied(mapping holdings,
    string campaignId, mapping payload)
{
    string attackerLocation = payload["attacker holding"];
    string defenderLocation = payload["defender holding"];
    string roundId = playerCampaignOutcomeId(campaignId, payload);
    mapping attackerApplied = member(holdings, attackerLocation) &&
        mappingp(holdings[attackerLocation]["applied campaigns"]) ?
        holdings[attackerLocation]["applied campaigns"] : ([]);
    mapping defenderApplied = member(holdings, defenderLocation) &&
        mappingp(holdings[defenderLocation]["applied campaigns"]) ?
        holdings[defenderLocation]["applied campaigns"] : ([]);
    return member(attackerApplied, roundId) &&
        member(defenderApplied, roundId);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int applyPlayerCampaignOutcome(object player,
    mapping holdings, string campaignId, mapping payload)
{
    int ret = 0;
    string attackerLocation = payload["attacker holding"];
    string defenderLocation = payload["defender holding"];
    mapping result = payload["result"];
    mapping context = playerCampaignOutcomeContext(player, holdings,
        payload);
    string roundId = playerCampaignOutcomeId(campaignId, payload);
    int defenderDone = mappingp(context) &&
        member(context["defender applied"], roundId);

    if (mappingp(result) && member(holdings, attackerLocation) &&
        member(holdings, defenderLocation) &&
        campaignOutcomeUnitsMatch(context, payload, campaignId))
    {
        if (result["breach"] && !defenderDone)
        {
            if (payload["target edge"]["edge action"] == "breach")
            {
                ret = applyCampaignEdgeBreach(player, holdings,
                    defenderLocation, payload["target edge"]);
            }
            else
            {
                ret = applyCampaignEdgeDamage(player, holdings,
                    defenderLocation, payload["target edge"]);
            }
        }
        else
        {
            ret = 1;
        }
        if (ret)
        {
            applyAttackerCampaignResult(holdings, campaignId,
                payload, context);
            applyDefenderCampaignResult(player, holdings, campaignId,
                payload, context);
            if (!member(result, "campaign complete") ||
                result["campaign complete"])
            {
                recordPlayerCampaignOutcome(holdings, campaignId,
                    context);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping playerCampaignCommanderSnapshot(object player,
    string location)
{
    mapping ret = ([
        "location": location,
        "roster": 0,
        "revision": 0,
        "commander ids": ([])
    ]);
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;

    if (mappingp(roster) && mappingp(roster["units"]))
    {
        ret["roster"] = roster;
        ret["revision"] = roster["revision"];
        foreach (string unitId, mapping unit in roster["units"])
        {
            if (mappingp(unit) && member(unit, "commander id"))
            {
                ret["commander ids"][unitId] = unit["commander id"];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restorePlayerCampaignCommanderSnapshot(
    mapping snapshot)
{
    mapping roster = snapshot["roster"];
    if (mappingp(roster) && mappingp(roster["units"]))
    {
        foreach (string unitId, mixed commanderId
            in snapshot["commander ids"])
        {
            if (mappingp(roster["units"][unitId]))
            {
                roster["units"][unitId]["commander id"] = commanderId;
            }
        }
        roster["revision"] = snapshot["revision"];
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int settlePlayerCampaignCommanderPostings(object player,
    mapping payload)
{
    int ret = 0;
    object service = getService("domain");

    if (objectp(player) && mappingp(payload) &&
        stringp(payload["attacker holding"]) &&
        stringp(payload["defender holding"]) && objectp(service))
    {
        mapping attackerSnapshot = playerCampaignCommanderSnapshot(player,
            payload["attacker holding"]);
        mapping defenderSnapshot =
            payload["defender holding"] != payload["attacker holding"] ?
            playerCampaignCommanderSnapshot(player,
                payload["defender holding"]) : 0;
        int changed =
            service->clearRemovedDomainUnitCommanderReferencesForPlayer(
                player, payload["attacker holding"]);
        if (payload["defender holding"] != payload["attacker holding"])
        {
            changed |=
                service->clearRemovedDomainUnitCommanderReferencesForPlayer(
                    player, payload["defender holding"]);
        }
        ret = 1;
        if (changed && !player->saveDomainCampaignSnapshotForService())
        {
            restorePlayerCampaignCommanderSnapshot(attackerSnapshot);
            if (mappingp(defenderSnapshot))
            {
                restorePlayerCampaignCommanderSnapshot(defenderSnapshot);
            }
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getRepairableDomainEdgesForPlayer(object player,
    string location)
{
    mapping ret = ([]);
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        !stringp(holdings[location]["active domain campaign"]) &&
        !stringp(holdings[location]["defending domain campaign"]))
    {
        mapping damaged = mappingp(
            holdings[location]["campaign damaged edges"]) ?
            holdings[location]["campaign damaged edges"] : ([]);
        mapping breached = mappingp(
            holdings[location]["campaign breached edges"]) ?
            holdings[location]["campaign breached edges"] : ([]);

        if (sizeof(damaged) || sizeof(breached))
        {
            object region = player->getDomainRegion(location);

            foreach (string edgeId in m_indices(damaged))
            {
                mapping edge = damaged[edgeId];
                if (mappingp(edge) &&
                    campaignEdgeIsMapped(region, edge["segment"],
                        edge["direction"], edge["destination"]) &&
                    !campaignEdgeIsOpen(region, edge["segment"],
                        edge["direction"], edge["destination"]))
                {
                    ret[edgeId] = edge + ([
                        "repair type": "damaged passage"
                    ]);
                }
            }

            foreach (string edgeId in m_indices(breached))
            {
                mapping edge = breached[edgeId];
                if (mappingp(edge) &&
                    campaignEdgeIsMapped(region, edge["segment"],
                        edge["direction"], edge["destination"]) &&
                    campaignEdgeIsOpen(region, edge["segment"],
                        edge["direction"], edge["destination"]))
                {
                    ret[edgeId] = edge + ([
                        "repair type": "breached gate"
                    ]);
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int repairCampaignDomainEdgeForPlayer(object player,
    string location, string edgeId)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping repairable = getRepairableDomainEdgesForPlayer(player, location);
    mapping edge = mappingp(repairable) && member(repairable, edgeId) ?
        repairable[edgeId] : 0;

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        mappingp(edge))
    {
        mapping snapshot = copyCampaignSnapshotValue(holdings[location]);
        int restoreOpen = edge["repair type"] != "breached gate";
        object region = player->getDomainRegion(location);
        mixed failure = catch(region->setDomainEdge(edge["segment"],
            edge["direction"], restoreOpen); nolog);

        if (!failure)
        {
            if (edge["repair type"] == "breached gate")
            {
                m_delete(holdings[location]["campaign breached edges"],
                    edgeId);
            }
            else
            {
                m_delete(holdings[location]["campaign damaged edges"],
                    edgeId);
            }
            holdings[location]["topology revision"] =
                to_int(holdings[location]["topology revision"]) + 1;
            player->setDomainRegionRevisionForService(location,
                holdings[location]["topology revision"]);

            mixed saveFailure = catch(ret = player->persistPlayerState(({}));
                nolog);
            if (ret)
            {
                ret = 1;
            }
            else
            {
                holdings[location] = snapshot;
                player->setDomainRegionRevisionForService(location,
                    to_int(snapshot["topology revision"]));
                mixed rollbackFailure = catch(region->setDomainEdge(
                    edge["segment"], edge["direction"], !restoreOpen);
                    nolog);
                if (rollbackFailure)
                {
                    raise_error(sprintf("Could not roll back live exits "
                        "after failed domain passage repair: %O\n",
                        rollbackFailure));
                }

                int uncertainSave =
                    function_exists("domainProjectStartNeedsReconnect",
                        player) &&
                    player->domainProjectStartNeedsReconnect();
                if (saveFailure && !uncertainSave)
                {
                    raise_error(sprintf("Could not persist domain passage "
                        "repair: %O\n", saveFailure));
                }
                if (uncertainSave)
                {
                    ret = 2;
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping playerCampaignNextRoundPayload(object player,
    string campaignId, mapping payload, mapping result)
{
    string attackerLocation = payload["attacker holding"];
    string defenderLocation = payload["defender holding"];
    string attackerId = payload["attacker unit id"];
    string defenderId = payload["defender unit id"];
    string oldRoundId = playerCampaignRoundId(campaignId, payload);
    int currentRound = intp(payload["round"]) ? payload["round"] : 1;
    int nextRound = currentRound + 1;
    mapping attackerRoster =
        player->getDomainUnitRosterForService(attackerLocation);
    mapping defenderRoster =
        player->getDomainUnitRosterForService(defenderLocation);
    mapping attacker = attackerRoster["units"][attackerId];
    mapping defender = defenderRoster["units"][defenderId];
    mapping results = mappingp(payload["round results"]) ?
        payload["round results"] + ([]) : ([]);
    object service = getService("domain");
    mapping ret = 0;

    results[oldRoundId] = result + ([]);
    if (mappingp(attacker) && mappingp(defender))
    {
        ret = payload + ([
            "phase": "orders",
            "round": nextRound,
            "round id": sprintf("%s:round:%d", campaignId, nextRound),
            "round results": results,
            "last round id": oldRoundId,
            "last round result": result + ([]),
            "attacker attack bonus": objectp(service) ?
                to_int(service->getOwnerCombatBonusForDomainUnit(player,
                    attacker["troop type"], "attack") * 100.0) +
                to_int(service->getDomainUnitEquipmentCombatBonus(attacker,
                    "attack") * 100.0) :
                payload["attacker attack bonus"],
            "defender defense bonus": objectp(service) ?
                to_int(service->getOwnerCombatBonusForDomainUnit(player,
                    defender["troop type"], "defense") * 100.0) +
                to_int(service->getDomainUnitEquipmentCombatBonus(defender,
                    "defense") * 100.0) :
                payload["defender defense bonus"],
            "attacker unit": attacker + ([]),
            "defender unit": defender + ([])
        ]);
        m_delete(ret, "order");
        m_delete(ret, "order committed by");
        m_delete(ret, "order committed at");
        m_delete(ret, "defender order");
        m_delete(ret, "defender ready by");
        m_delete(ret, "defender ready at");
        m_delete(ret, "result");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping commitCampaignOutcome(object player,
    mapping holdings, string campaignId, int expectedCampaignRevision,
    mapping payload)
{
    mapping ret = 0;
    mapping persistedPayload = 0;
    string expectedStatus = payload["result"]["campaign complete"] ?
        "completed" : "active";
    string attackerLocation = payload["attacker holding"];
    string defenderLocation = payload["defender holding"];
    mapping attackerSnapshot = copyCampaignSnapshotValue(
        holdings[attackerLocation]);
    mapping defenderSnapshot = copyCampaignSnapshotValue(
        holdings[defenderLocation]);
    int applied = 0;
    mixed failure = catch(applied = applyPlayerCampaignOutcome(player,
        holdings, campaignId, payload); nolog);

    if (!failure && applied)
    {
        if (payload["result"]["campaign complete"])
        {
            failure = catch(ret =
                player->persistDomainCampaignCompletion(campaignId,
                    expectedCampaignRevision, payload); nolog);
        }
        else
        {
            persistedPayload = playerCampaignNextRoundPayload(player,
                campaignId, payload, payload["result"]);
            if (mappingp(persistedPayload))
            {
                failure = catch(ret =
                    player->persistDomainCampaignRoundProgression(
                        campaignId, expectedCampaignRevision,
                        persistedPayload); nolog);
            }
            else
            {
                failure = 1;
            }
        }
    }

    if (failure || !mappingp(ret) || ret["status"] != expectedStatus)
    {
        restoreCampaignOutcomeSnapshot(player, holdings, attackerLocation,
            defenderLocation, attackerSnapshot, defenderSnapshot, payload);
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
private nomask mapping playerCampaignReference(mapping holdings,
    string location)
{
    mapping ret = ([
        "id": 0,
        "role": "attacker"
    ]);

    if (member(holdings, location))
    {
        mapping holding = holdings[location];
        ret["id"] = holding["active domain campaign"];
        if (!stringp(ret["id"]))
        {
            ret["id"] = holding["defending domain campaign"];
            if (stringp(ret["id"]))
            {
                ret["role"] = "defender";
            }
            else
            {
                ret["id"] = holding["last domain campaign"];
                if (!stringp(ret["id"]))
                {
                    ret["id"] = holding["last defending campaign"];
                    ret["role"] = "defender";
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCampaignRecordMatches(mapping record,
    mapping payload, object player, string location, string role)
{
    return mappingp(payload) &&
        (role == "attacker" ?
            payload["attacker holding"] == location :
            payload["defender holding"] == location) &&
        record["participant"] ==
            "player:" + lower_case(player->RealName()) &&
        record["holding"] == payload["attacker holding"] + "->" +
            payload["defender holding"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyCompletedCampaignRecord(object player,
    mapping holdings, string campaignId, mapping payload)
{
    int previouslyApplied =
        campaignOutcomeApplied(holdings, campaignId, payload);
    int ret = applyPlayerCampaignOutcome(player, holdings, campaignId,
        payload);
    if (ret && payload["result"]["campaign complete"])
    {
        ret = settlePlayerCampaignCommanderPostings(player, payload);
    }
    else if (ret && !previouslyApplied)
    {
        ret = player->saveDomainCampaignSnapshotForService();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPlayerDomainCampaign(object player,
    mapping holdings, string attackerLocation)
{
    mapping ret = 0;
    mapping reference = playerCampaignReference(holdings, attackerLocation);
    if (stringp(reference["id"]))
    {
        mapping record = getCampaignDataAccess()->loadSharedCampaign(
            reference["id"]);
        mapping payload = mappingp(record) ? record["payload"] : 0;

        if (playerCampaignRecordMatches(record, payload, player,
            attackerLocation, reference["role"]))
        {
            int effectsApplied = 1;
            if (record["status"] == "completed")
            {
                effectsApplied = applyCompletedCampaignRecord(player,
                    holdings, reference["id"], payload);
            }
            ret = payload + ([
                "id": reference["id"],
                "status": record["status"],
                "revision": record["revision"],
                "effects applied": effectsApplied,
                "round": intp(payload["round"]) ? payload["round"] : 1,
                "round id": playerCampaignRoundId(reference["id"],
                    payload),
                "campaign role": reference["role"]
            ]);
        }
    }
    return ret;
}

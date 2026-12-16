//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/campaign-support.c";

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
    int attackerDone = member(context["attacker applied"], campaignId);
    int defenderDone = member(context["defender applied"], campaignId);
    int ret = mappingp(attacker) && mappingp(defender);

    if (ret && !attackerDone)
    {
        ret = attacker["status"] == "mustered" &&
            attacker["deployment"] == "campaign:" + campaignId &&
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
    mapping attacker = context["attacker"];
    mapping applied = context["attacker applied"];

    if (!member(applied, campaignId))
    {
        int lost = payload["result"]["attacker casualties"][unitId];
        object service = getService("domain");
        int providerActive =
            (!member(attacker, "provider active") ||
                attacker["provider active"]) &&
            objectp(service) &&
            service->isCommittedDomainUnitProvider(holdings, location,
                attacker["return station"]);
        attacker["strength"] = max(({ 0, attacker["strength"] - lost }));
        attacker["station"] = providerActive ?
            attacker["return station"] + ([]) : 0;
        attacker["return station"] = 0;
        attacker["deployment"] = 0;
        attacker["status"] = attacker["strength"] > 0 ?
            (providerActive ? "stationed" : "unavailable") : "destroyed";
        if (attacker["status"] == "destroyed")
        {
            attacker["station"] = 0;
        }
        context["attacker roster"]["revision"]++;
        if (!mappingp(holdings[location]["applied campaigns"]))
        {
            holdings[location]["applied campaigns"] = ([]);
        }
        holdings[location]["applied campaigns"][campaignId] = 1;
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void applyDefenderCampaignResult(mapping holdings,
    string campaignId, mapping payload, mapping context)
{
    string location = context["defender location"];
    string unitId = context["defender id"];
    mapping defender = context["defender"];

    if (!member(context["defender applied"], campaignId))
    {
        int lost = payload["result"]["defender casualties"][unitId];
        defender["strength"] = max(({ 0, defender["strength"] - lost }));
        if (defender["strength"] <= 0)
        {
            defender["status"] = "destroyed";
            defender["station"] = 0;
        }
        context["defender roster"]["revision"]++;
        if (!mappingp(holdings[location]["applied campaigns"]))
        {
            holdings[location]["applied campaigns"] = ([]);
        }
        holdings[location]["applied campaigns"][campaignId] = 1;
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
protected nomask int applyPlayerCampaignOutcome(object player,
    mapping holdings, string campaignId, mapping payload)
{
    int ret = 0;
    string attackerLocation = payload["attacker holding"];
    string defenderLocation = payload["defender holding"];
    mapping result = payload["result"];
    mapping context = playerCampaignOutcomeContext(player, holdings,
        payload);
    int defenderDone = mappingp(context) &&
        member(context["defender applied"], campaignId);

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
            applyDefenderCampaignResult(holdings, campaignId, payload,
                context);
            recordPlayerCampaignOutcome(holdings, campaignId, context);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping commitCampaignOutcome(object player,
    mapping holdings, string campaignId, int expectedCampaignRevision,
    mapping payload)
{
    mapping ret = 0;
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
        failure = catch(ret = player->persistDomainCampaignCompletion(
            campaignId, expectedCampaignRevision, payload); nolog);
    }

    if (failure || !mappingp(ret) || ret["status"] != "completed")
    {
        restoreCampaignOutcomeSnapshot(player, holdings, attackerLocation,
            defenderLocation, attackerSnapshot, defenderSnapshot, payload);
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignOutcomeApplied(mapping holdings,
    string campaignId, mapping payload)
{
    string attackerLocation = payload["attacker holding"];
    string defenderLocation = payload["defender holding"];
    mapping attackerApplied = member(holdings, attackerLocation) &&
        mappingp(holdings[attackerLocation]["applied campaigns"]) ?
        holdings[attackerLocation]["applied campaigns"] : ([]);
    mapping defenderApplied = member(holdings, defenderLocation) &&
        mappingp(holdings[defenderLocation]["applied campaigns"]) ?
        holdings[defenderLocation]["applied campaigns"] : ([]);
    return member(attackerApplied, campaignId) &&
        member(defenderApplied, campaignId);
}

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
    if (ret && !previouslyApplied)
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
                "campaign role": reference["role"]
            ]);
        }
    }
    return ret;
}

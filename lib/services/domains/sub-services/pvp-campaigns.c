//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/campaign-support.c";

#define DOMAIN_CAMPAIGN_WINDOW 86400

private nosave mapping campaignOwnersById = ([]);

/////////////////////////////////////////////////////////////////////////////
private nomask int pvpCampaignTestOwner(string campaignId)
{
    return mappingp(campaignOwnersById[campaignId]) &&
        campaignOwnersById[campaignId]["test owner mode"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignOwnersAreOnline(string campaignId,
    object attacker, object defender)
{
    int testOwnerMode = pvpCampaignTestOwner(campaignId);
    return testOwnerMode ||
        (objectp(attacker) && interactive(attacker) &&
            objectp(defender) && interactive(defender));
}

/////////////////////////////////////////////////////////////////////////////
private nomask string campaignOwnerIdentity(object player)
{
    string ret = 0;
    if (objectp(player) && function_exists("RealName", player) &&
        stringp(player->RealName()) && sizeof(player->RealName()))
    {
        ret = "player:" + lower_case(player->RealName());
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignOwnerHasHolding(object player, string location)
{
    return objectp(player) && stringp(location) &&
        function_exists("getPlayerHoldingLocations", player) &&
        member(player->getPlayerHoldingLocations(), location) >= 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerCanUseDomainCampaigns(object player)
{
    string requiredResearch =
        "/lib/instances/research/domains/troops/troops/basicTroops.c";
    return objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping pvpCampaignDefenseUnit(object player,
    mapping holdings, string location, string segment)
{
    mapping ret = 0;
    mapping roster = player->getDomainUnitRoster(location);
    string *unitIds = mappingp(roster) ?
        sort_array(m_indices(roster), (: $1 < $2 :)) : ({});

    if (!campaignLocksHolding(holdings, location))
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
                    ret = unit + ([ "unit id": unitIds[index] ]);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping *pvpCampaignEdges(object player, string location)
{
    mapping *ret = ({});
    object region = objectp(player) ?
        player->getDomainRegion(location) : 0;

    if (objectp(region))
    {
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
                mapping exit = mappingp(exits) &&
                    member(exits, direction) ? exits[direction] : 0;
                mapping edge = mappingp(exit) &&
                    exit["region"] == region ?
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
            mapping *breachableEdges =
                region->getCampaignBreachableEdges();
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
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object findOnlineDomainCampaignOwner(string realName)
{
    object ret = 0;
    if (stringp(realName) && sizeof(realName))
    {
        foreach (object user in users())
        {
            if (!objectp(ret) && objectp(user) && interactive(user) &&
                function_exists("RealName", user) &&
                lower_case(user->RealName()) == lower_case(realName))
            {
                ret = user;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask object campaignOwnerForId(string campaignId, string role,
    string realName)
{
    object ret = mappingp(campaignOwnersById[campaignId]) &&
        objectp(campaignOwnersById[campaignId][role]) ?
        campaignOwnersById[campaignId][role] : 0;
    if (!objectp(ret))
    {
        ret = findOnlineDomainCampaignOwner(realName);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addCampaignInvitation(mapping holding,
    string campaignId)
{
    int ret = 0;
    if (mappingp(holding) && stringp(campaignId))
    {
        mapping invitations =
            mappingp(holding["incoming domain campaigns"]) ?
            holding["incoming domain campaigns"] + ([]) : ([]);
        invitations[campaignId] = 1;
        holding["incoming domain campaigns"] = invitations;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void removeCampaignInvitation(mapping holding,
    string campaignId)
{
    if (mappingp(holding) &&
        mappingp(holding["incoming domain campaigns"]))
    {
        m_delete(holding["incoming domain campaigns"], campaignId);
        if (!sizeof(holding["incoming domain campaigns"]))
        {
            m_delete(holding, "incoming domain campaigns");
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignOwnerIsEligible(object player,
    mapping holdings, string location)
{
    return objectp(player) && mappingp(holdings) &&
        campaignOwnerHasHolding(player, location) &&
        member(holdings, location) &&
        playerCanUseDomainCampaigns(player) &&
        !campaignLocksHolding(holdings, location) &&
        !campaignHasPendingProjects(holdings, location);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignUnitMatchesSnapshot(mapping unit,
    mapping snapshot, string requiredStatus, string deploymentId)
{
    int ret = mappingp(unit) && mappingp(snapshot) &&
        unit["status"] == requiredStatus;
    if (ret)
    {
        ret = unit["strength"] == snapshot["strength"] &&
            unit["troop type"] == snapshot["troop type"] &&
            sameCampaignProvider(unit["home provider"],
                snapshot["home provider"]) &&
            unit["commander id"] == snapshot["commander id"];
        if (requiredStatus == "mustered")
        {
            ret = ret && unit["deployment"] == deploymentId &&
                sameCampaignProvider(unit["return station"],
                    snapshot["return station"]);
        }
        else
        {
            ret = ret && sameCampaignProvider(unit["station"],
                snapshot["station"]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping campaignUnit(object player, string location,
    string unitId)
{
    mapping roster = objectp(player) ?
        player->getDomainUnitRosterForService(location) : 0;
    mapping ret = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ?
        roster["units"][unitId] : 0;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int targetEdgeStillValid(object defender,
    string location, mapping edge)
{
    object region = objectp(defender) ?
        defender->getDomainRegion(location) : 0;
    return campaignEdgeIsTargetable(region, edge);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getConsentingDomainCampaignTargets(object attacker,
    string attackerLocation, string attackerUnitId)
{
    mapping ret = ([]);
    mapping attackerHoldings = objectp(attacker) ?
        attacker->getDomainHoldingsForService() : 0;
    mapping attackerUnit = campaignUnit(attacker, attackerLocation,
        attackerUnitId);

    if (campaignOwnerIsEligible(attacker, attackerHoldings,
        attackerLocation) && mappingp(attackerUnit) &&
        campaignUnitIsValid(attackerHoldings, attackerLocation,
            attackerUnit, "stationed"))
    {
        foreach (object defender in users())
        {
            if (objectp(defender) && interactive(defender) &&
                defender != attacker &&
                function_exists("getDomainHoldingsForService", defender) &&
                campaignOwnerIdentity(defender) !=
                    campaignOwnerIdentity(attacker) &&
                playerCanUseDomainCampaigns(defender))
            {
                mapping defenderHoldings =
                    defender->getDomainHoldingsForService();
                foreach (string location in
                    defender->getPlayerHoldingLocations())
                {
                    if (campaignOwnerIsEligible(defender,
                        defenderHoldings, location))
                    {
                        mapping *edges = pvpCampaignEdges(defender,
                            location);
                        foreach (mapping edge in edges)
                        {
                            mapping defenderUnit =
                                pvpCampaignDefenseUnit(defender,
                                    defenderHoldings, location,
                                    edge["segment"]);
                            if (mappingp(defenderUnit))
                            {
                                edge["defender unit id"] =
                                    defenderUnit["unit id"];
                                string targetKey = sprintf("%s|%s|%s|%s",
                                    lower_case(defender->RealName()),
                                    location, edge["segment"],
                                    edge["direction"]);
                                ret[targetKey] = ([
                                    "defender owner":
                                        lower_case(defender->RealName()),
                                    "defender holding": location,
                                    "attacker holding": attackerLocation,
                                    "attacker unit id": attackerUnitId,
                                    "defender unit id":
                                        defenderUnit["unit id"],
                                    "target edge": edge + ([])
                                ]);
                            }
                        }
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int proposePlayerDomainCampaign(object attacker,
    object defender, string attackerLocation, string defenderLocation,
    string attackerUnitId, string campaignId, mapping targetEdge)
{
    int ret = 0;
    mapping attackerHoldings = objectp(attacker) ?
        attacker->getDomainHoldingsForService() : 0;
    mapping defenderHoldings = objectp(defender) ?
        defender->getDomainHoldingsForService() : 0;
    mapping attackerUnit = campaignUnit(attacker, attackerLocation,
        attackerUnitId);
    mapping defenderUnit = objectp(defender) &&
        campaignOwnerHasHolding(defender, defenderLocation) ?
        pvpCampaignDefenseUnit(defender, defenderHoldings,
            defenderLocation,
            mappingp(targetEdge) ? targetEdge["segment"] : 0) : 0;
    int defenderSelectionMatches = mappingp(defenderUnit) &&
        (!mappingp(targetEdge) ||
            !stringp(targetEdge["defender unit id"]) ||
            targetEdge["defender unit id"] == defenderUnit["unit id"]);
    object region = objectp(defender) ?
        defender->getDomainRegion(defenderLocation) : 0;
    string attackerIdentity = campaignOwnerIdentity(attacker);
    string defenderIdentity = campaignOwnerIdentity(defender);
    int eligible = attackerIdentity != defenderIdentity &&
        campaignOwnerIsEligible(attacker, attackerHoldings,
            attackerLocation) &&
        campaignOwnerIsEligible(defender, defenderHoldings,
            defenderLocation) &&
        mappingp(attackerUnit) && defenderSelectionMatches &&
        campaignUnitIsValid(attackerHoldings, attackerLocation,
            attackerUnit, "stationed") &&
        campaignEdgeIsTargetable(region, targetEdge) &&
        stringp(campaignId) && sizeof(campaignId) &&
        sizeof(campaignId) <= 160;

    if (eligible)
    {
        mapping payload = ([
            "phase": "proposed",
            "round": 1,
            "round id": campaignId + ":round:1",
            "attacker owner": lower_case(attacker->RealName()),
            "defender owner": lower_case(defender->RealName()),
            "attacker holding": attackerLocation,
            "defender holding": defenderLocation,
            "attacker unit id": attackerUnitId,
            "defender unit id": defenderUnit["unit id"],
            "attacker unit": attackerUnit + ([]),
            "target edge": targetEdge + ([]),
            "proposed at": time()
        ]);
        mapping created = 0;
        mixed failure = catch(created =
            getCampaignDataAccess()->createSharedCampaign(campaignId,
                attackerIdentity,
                attackerLocation + "->" + defenderLocation, payload);
            nolog);
        if (!failure && mappingp(created) &&
            created["id"] == campaignId)
        {
            object caller = previous_object();
            int testOwnerMode = objectp(caller) &&
                member(inherit_list(caller),
                    "/lib/tests/framework/testFixture.c") >= 0;
            campaignOwnersById[campaignId] = ([
                "attacker": attacker,
                "defender": defender,
                "test owner mode": testOwnerMode
            ]);
            addCampaignInvitation(
                defenderHoldings[defenderLocation], campaignId);
            if (defender->saveDomainCampaignSnapshotForService())
            {
                ret = 1;
                if (interactive(defender))
                {
                    tell_object(defender, sprintf(
                        "%s proposed a domain campaign against %s. "
                        "Review it in troop management.\n",
                        capitalize(attacker->RealName()),
                        defenderLocation));
                }
            }
            else
            {
                removeCampaignInvitation(
                    defenderHoldings[defenderLocation], campaignId);
                catch(getCampaignDataAccess()->
                    compareAndSwapSharedCampaign(campaignId,
                        created["revision"], "cancelled",
                        payload + ([ "phase": "cancelled" ])); nolog);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPlayerDomainCampaignInvitations(object defender,
    string location)
{
    mapping ret = ([]);
    mapping holdings = objectp(defender) ?
        defender->getDomainHoldingsForService() : 0;
    mapping invitations = mappingp(holdings) &&
        member(holdings, location) &&
        mappingp(holdings[location]["incoming domain campaigns"]) ?
        holdings[location]["incoming domain campaigns"] : ([]);

    if (campaignOwnerIsEligible(defender, holdings, location))
    {
        foreach (string campaignId in m_indices(invitations))
        {
            mapping record =
                getCampaignDataAccess()->loadSharedCampaign(campaignId);
            mapping payload = mappingp(record) ?
                record["payload"] : 0;
            if (mappingp(record) && record["status"] == "active" &&
                mappingp(payload) && payload["phase"] == "proposed" &&
                payload["defender owner"] ==
                    lower_case(defender->RealName()) &&
                payload["defender holding"] == location &&
                record["holding"] == payload["attacker holding"] + "->" +
                    location)
            {
                ret[campaignId] = payload + ([ "id": campaignId ]);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int proposalIsAuthorized(mapping record, mapping payload,
    object defender, mapping holdings, string location, string campaignId)
{
    int ret = mappingp(record) && mappingp(payload);
    if (ret)
    {
        ret =
        record["status"] == "active" && payload["phase"] == "proposed" &&
        campaignOwnerIdentity(defender) ==
            "player:" + lower_case(payload["defender owner"]) &&
        lower_case(defender->RealName()) == payload["defender owner"] &&
        payload["defender holding"] == location &&
        record["holding"] == payload["attacker holding"] + "->" + location &&
        member(holdings, location) &&
        mappingp(holdings[location]["incoming domain campaigns"]) &&
        member(holdings[location]["incoming domain campaigns"],
            campaignId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void releaseCampaignUnit(object owner, string location,
    string unitId, string campaignId)
{
    mapping roster = objectp(owner) ?
        owner->getDomainUnitRosterForService(location) : 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ? roster["units"][unitId] : 0;
    object service = getService("domain");
    string deployment = "campaign:" + campaignId;
    if (mappingp(unit) && unit["status"] == "mustered" &&
        unit["deployment"] == deployment && objectp(service))
    {
        service->recallDomainUnit(roster, unitId, deployment);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void clearCampaignOwnerState(object owner,
    mapping payload, string campaignId, string role)
{
    string location = role == "attacker" ?
        payload["attacker holding"] : payload["defender holding"];
    string key = role == "attacker" ?
        "active domain campaign" : "defending domain campaign";
    mapping holdings = objectp(owner) ?
        owner->getDomainHoldingsForService() : 0;
    if (mappingp(holdings) && member(holdings, location))
    {
        string unitId = payload[role + " unit id"];
        releaseCampaignUnit(owner, location, unitId, campaignId);
        if (holdings[location][key] == campaignId)
        {
            m_delete(holdings[location], key);
        }
        if (role == "defender")
        {
            removeCampaignInvitation(holdings[location], campaignId);
        }
        owner->saveDomainCampaignSnapshotForService();
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int releaseCampaignSnapshotUnit(mapping holdings,
    string location, string unitId, string campaignId)
{
    int ret = 0;
    mapping holding = mappingp(holdings) && member(holdings, location) ?
        holdings[location] : 0;
    mapping roster = mappingp(holding) &&
        mappingp(holding["unit roster"]) ?
        holding["unit roster"] : 0;
    mapping unit = mappingp(roster) && mappingp(roster["units"]) &&
        member(roster["units"], unitId) ?
        roster["units"][unitId] : 0;

    if (mappingp(unit) && unit["status"] == "mustered" &&
        unit["deployment"] == "campaign:" + campaignId)
    {
        object service = getService("domain");
        int providerActive = objectp(service) &&
            mappingp(unit["return station"]) &&
            service->isCommittedDomainUnitProvider(holdings, location,
                unit["return station"]);
        unit["station"] = providerActive ?
            unit["return station"] + ([]) : 0;
        unit["status"] = providerActive ? "stationed" : "unavailable";
        unit["return station"] = 0;
        unit["deployment"] = 0;
        roster["revision"]++;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping processExpiredPvpCampaignsInSnapshot(
    mapping playerData, int now)
{
    mapping ret = ([ "success": 0, "changed": 0, "processed": 0 ]);
    mapping holdings = mappingp(playerData) &&
        mappingp(playerData["holdings"]) ?
        playerData["holdings"] : 0;

    if (mappingp(holdings) && intp(now) && now > 0)
    {
        ret["success"] = 1;
        foreach (string location in m_indices(holdings))
        {
            mapping holding = holdings[location];
            string campaignId = mappingp(holding) ?
                holding["active domain campaign"] : 0;
            string role = "attacker";
            if (!stringp(campaignId))
            {
                campaignId = mappingp(holding) ?
                    holding["defending domain campaign"] : 0;
                role = "defender";
            }
            if (stringp(campaignId))
            {
                mapping record =
                    getCampaignDataAccess()->loadSharedCampaign(
                        campaignId);
                mapping payload = mappingp(record) ?
                    record["payload"] : 0;

                if (mappingp(record) && mappingp(payload) &&
                    record["status"] == "active" &&
                    payload["phase"] == "orders" &&
                    intp(payload["deadline"]) &&
                    now >= payload["deadline"])
                {
                    if (!member(payload, "order"))
                    {
                        mapping cancelled = 0;
                        mixed failure = catch(cancelled =
                            getCampaignDataAccess()->
                                compareAndSwapSharedCampaign(campaignId,
                                    record["revision"], "cancelled",
                                    payload + ([ "phase": "cancelled" ]));
                            nolog);
                        if (!failure && mappingp(cancelled))
                        {
                            record = cancelled;
                            payload = cancelled["payload"];
                        }
                    }
                    else if (payload["order"] == "assault" &&
                        !member(payload, "defender order"))
                    {
                        mapping defaulted = 0;
                        mixed failure = catch(defaulted =
                            getCampaignDataAccess()->
                                compareAndSwapSharedCampaign(campaignId,
                                    record["revision"], "active",
                                    payload + ([
                                        "defender order": "hold",
                                        "defender order source":
                                            "standing default",
                                        "defender ready at":
                                            payload["deadline"]
                                    ])); nolog);
                        if (!failure && mappingp(defaulted))
                        {
                            record = defaulted;
                            payload = defaulted["payload"];
                        }
                    }
                }

                if (mappingp(record) && record["status"] == "cancelled" &&
                    mappingp(payload))
                {
                    string expectedOwner = role == "attacker" ?
                        payload["attacker owner"] :
                        payload["defender owner"];
                    string expectedLocation = role == "attacker" ?
                        payload["attacker holding"] :
                        payload["defender holding"];
                    if (stringp(playerData["name"]) &&
                        lower_case(playerData["name"]) ==
                            lower_case(expectedOwner) &&
                        expectedLocation == location)
                    {
                        if (releaseCampaignSnapshotUnit(holdings,
                            location, payload[role + " unit id"],
                            campaignId))
                        {
                            ret["changed"] = 1;
                        }
                        m_delete(holding, role == "attacker" ?
                            "active domain campaign" :
                            "defending domain campaign");
                        if (role == "defender")
                        {
                            removeCampaignInvitation(holding, campaignId);
                        }
                        ret["changed"] = 1;
                        ret["processed"]++;
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int cancelConsentingCampaign(mapping record,
    mapping payload, string campaignId)
{
    int ret = 0;
    mapping updated = 0;
    mixed failure = catch(updated =
        getCampaignDataAccess()->compareAndSwapSharedCampaign(
            campaignId, record["revision"], "cancelled",
            payload + ([ "phase": "cancelled" ])); nolog);
    if (!failure && mappingp(updated) &&
        updated["status"] == "cancelled")
    {
        object attacker = campaignOwnerForId(campaignId, "attacker",
            payload["attacker owner"]);
        object defender = campaignOwnerForId(campaignId, "defender",
            payload["defender owner"]);
        ret = 1;
        if (objectp(attacker))
        {
            clearCampaignOwnerState(attacker, payload, campaignId,
                "attacker");
        }
        if (objectp(defender))
        {
            clearCampaignOwnerState(defender, payload, campaignId,
                "defender");
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int declinePlayerDomainCampaign(object defender,
    string location, string campaignId)
{
    int ret = 0;
    mapping holdings = objectp(defender) ?
        defender->getDomainHoldingsForService() : 0;
    mapping record = getCampaignDataAccess()->loadSharedCampaign(
        campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;

    if (proposalIsAuthorized(record, payload, defender, holdings, location,
        campaignId))
    {
        ret = cancelConsentingCampaign(record, payload, campaignId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int acceptPlayerDomainCampaign(object defender,
    string location, string campaignId, string defenderUnitId)
{
    int ret = 0;
    mapping defenderHoldings = objectp(defender) ?
        defender->getDomainHoldingsForService() : 0;
    mapping record = getCampaignDataAccess()->loadSharedCampaign(
        campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;
    object attacker = mappingp(payload) ?
        campaignOwnerForId(campaignId, "attacker",
            payload["attacker owner"]) : 0;
    mapping attackerHoldings = objectp(attacker) ?
        attacker->getDomainHoldingsForService() : 0;
    string attackerLocation = mappingp(payload) ?
        payload["attacker holding"] : 0;
    mapping attackerUnit = objectp(attacker) ?
        campaignUnit(attacker, attackerLocation,
            payload["attacker unit id"]) : 0;
    mapping defenderUnit = campaignUnit(defender, location,
        defenderUnitId);
    mapping targetEdge = mappingp(payload) ? payload["target edge"] : 0;
    object service = getService("domain");
    object region = objectp(defender) ?
        defender->getDomainRegion(location) : 0;
    string deploymentId = "campaign:" + campaignId;
    int eligible = proposalIsAuthorized(record, payload, defender,
            defenderHoldings, location, campaignId) &&
        objectp(attacker) &&
        campaignOwnersAreOnline(campaignId, attacker, defender) &&
        campaignOwnerIsEligible(attacker, attackerHoldings,
            attackerLocation) &&
        campaignOwnerIsEligible(defender, defenderHoldings, location) &&
        campaignUnitIsValid(attackerHoldings, attackerLocation,
            attackerUnit, "stationed") &&
        campaignUnitIsValid(defenderHoldings, location, defenderUnit,
            "stationed") &&
        (!stringp(payload["defender unit id"]) ||
            payload["defender unit id"] == defenderUnitId) &&
        campaignUnitCanDefendAtSegment(defender, location, defenderUnit,
            mappingp(targetEdge) ? targetEdge["segment"] : 0) &&
        campaignEdgeIsTargetable(region, targetEdge) &&
        objectp(service);

    if (eligible && service->musterDomainUnit(
        attacker->getDomainUnitRosterForService(attackerLocation),
        payload["attacker unit id"], deploymentId))
    {
        if (service->musterDomainUnit(
            defender->getDomainUnitRosterForService(location),
            defenderUnitId, deploymentId))
        {
            mapping attackerMustered = campaignUnit(attacker,
                attackerLocation, payload["attacker unit id"]);
            mapping defenderMustered = campaignUnit(defender, location,
                defenderUnitId);
            mapping updatedPayload = payload + ([
                "phase": "orders",
                "round": 1,
                "round id": campaignId + ":round:1",
                "defender unit id": defenderUnitId,
                "defender unit": defenderMustered + ([]),
                "attacker unit": attackerMustered + ([]),
                "attacker attack bonus": to_int(
                    service->getOwnerCombatBonusForDomainUnit(attacker,
                        attackerMustered["troop type"], "attack") * 100.0) +
                    to_int(service->getDomainUnitEquipmentCombatBonus(
                        attackerMustered, "attack") * 100.0),
                "defender defense bonus": to_int(
                    service->getOwnerCombatBonusForDomainUnit(defender,
                        defenderMustered["troop type"], "defense") * 100.0) +
                    to_int(service->getDomainUnitEquipmentCombatBonus(
                        defenderMustered, "defense") * 100.0),
                "attacker commander bonus": to_int(
                    service->getDomainUnitCommanderBonusForPlayer(
                        attacker, attackerLocation, attackerMustered,
                        "attack") * 100.0),
                "defender commander bonus": to_int(
                    service->getDomainUnitCommanderBonusForPlayer(
                        defender, location, defenderMustered,
                        "defense") * 100.0),
                "started at": time(),
                "deadline": time() + DOMAIN_CAMPAIGN_WINDOW
            ]);
            updatedPayload["fixed emplacement defense"] =
                service->getFixedEmplacementDefenseForPlayer(defender,
                    location, payload["target edge"]["segment"]);
            mapping updated = 0;
            mixed failure = catch(updated =
                getCampaignDataAccess()->compareAndSwapSharedCampaign(
                    campaignId, record["revision"], "active",
                    updatedPayload); nolog);

            if (!failure && mappingp(updated) &&
                updated["payload"]["phase"] == "orders")
            {
                attackerHoldings[attackerLocation]
                    ["active domain campaign"] = campaignId;
                defenderHoldings[location]
                    ["defending domain campaign"] = campaignId;
                removeCampaignInvitation(defenderHoldings[location],
                    campaignId);
                int attackerSaved =
                    attacker->saveDomainCampaignSnapshotForService();
                int defenderSaved =
                    defender->saveDomainCampaignSnapshotForService();
                if (attackerSaved && defenderSaved)
                {
                    ret = 1;
                }
                else
                {
                    mapping refreshed =
                        getCampaignDataAccess()->loadSharedCampaign(
                            campaignId);
                    if (mappingp(refreshed) &&
                        refreshed["status"] == "active")
                    {
                        cancelConsentingCampaign(refreshed,
                            refreshed["payload"], campaignId);
                    }
                }
            }
            else
            {
                releaseCampaignUnit(attacker, attackerLocation,
                    payload["attacker unit id"], campaignId);
                releaseCampaignUnit(defender, location,
                    defenderUnitId, campaignId);
            }
        }
        else
        {
            releaseCampaignUnit(attacker, attackerLocation,
                payload["attacker unit id"], campaignId);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignRoleIsAuthorized(object player,
    mapping record, mapping payload, string location, string role)
{
    int ret = mappingp(record) && mappingp(payload);
    if (ret)
    {
        string expectedOwner = role == "attacker" ?
            payload["attacker owner"] : payload["defender owner"];
        string expectedLocation = role == "attacker" ?
            payload["attacker holding"] : payload["defender holding"];
        ret = stringp(expectedOwner) && stringp(expectedLocation) &&
        campaignOwnerIdentity(player) ==
            "player:" + lower_case(expectedOwner) &&
        location == expectedLocation &&
        stringp(payload["attacker owner"]) &&
        stringp(payload["defender owner"]) &&
        stringp(payload["attacker holding"]) &&
        stringp(payload["defender holding"]) &&
        record["participant"] ==
            "player:" + lower_case(payload["attacker owner"]) &&
        record["holding"] == payload["attacker holding"] + "->" +
            payload["defender holding"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void reconcileCampaignDeadline(mapping record,
    mapping payload, string campaignId)
{
    if (mappingp(record) && mappingp(payload) &&
        record["status"] == "active" && payload["phase"] == "orders" &&
        intp(payload["deadline"]) && time() >= payload["deadline"])
    {
        if (!member(payload, "order"))
        {
            cancelConsentingCampaign(record, payload, campaignId);
        }
        else if (payload["order"] == "assault" &&
            !member(payload, "defender order"))
        {
            mapping updated = 0;
            catch(updated =
                getCampaignDataAccess()->compareAndSwapSharedCampaign(
                    campaignId, record["revision"], "active",
                    payload + ([
                        "defender order": "hold",
                        "defender order source": "standing default",
                        "defender ready at": payload["deadline"]
                    ])); nolog);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void processExpiredPvpCampaignsForOnlineOwners()
{
    foreach (object owner in users())
    {
        if (objectp(owner) && interactive(owner) &&
            function_exists("getPlayerHoldingLocations", owner))
        {
            mapping holdings = owner->getDomainHoldingsForService();
            foreach (string location in owner->getPlayerHoldingLocations())
            {
                string campaignId = member(holdings, location) ?
                    holdings[location]["active domain campaign"] : 0;
                if (!stringp(campaignId) && member(holdings, location))
                {
                    campaignId =
                        holdings[location]["defending domain campaign"];
                }
                if (stringp(campaignId))
                {
                    mapping record =
                        getCampaignDataAccess()->loadSharedCampaign(
                            campaignId);
                    mapping payload = mappingp(record) ?
                        record["payload"] : 0;
                    reconcileCampaignDeadline(record, payload, campaignId);
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyConsentingCampaignOutcome(object player,
    mapping holdings, string campaignId, mapping payload, string role);

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getConsentingPlayerDomainCampaign(object player,
    string location)
{
    mapping ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    string campaignId = 0;
    string role = 0;

    if (mappingp(holdings) && member(holdings, location))
    {
        campaignId = holdings[location]["active domain campaign"];
        role = "attacker";
        if (!stringp(campaignId))
        {
            campaignId = holdings[location]["defending domain campaign"];
            role = "defender";
        }
        if (!stringp(campaignId))
        {
            campaignId = holdings[location]["last domain campaign"];
            role = "attacker";
        }
        if (!stringp(campaignId))
        {
            campaignId = holdings[location]["last defending campaign"];
            role = "defender";
        }
    }

    if (stringp(campaignId))
    {
        mapping record =
            getCampaignDataAccess()->loadSharedCampaign(campaignId);
        mapping payload = mappingp(record) ? record["payload"] : 0;
        if (campaignRoleIsAuthorized(player, record, payload, location,
            role))
        {
            reconcileCampaignDeadline(record, payload, campaignId);
            record = getCampaignDataAccess()->loadSharedCampaign(
                campaignId);
            payload = mappingp(record) ? record["payload"] : 0;
            int effectsApplied = 1;
            if (mappingp(record) && record["status"] == "completed" &&
                mappingp(payload["result"]))
            {
                effectsApplied = applyConsentingCampaignOutcome(player,
                    holdings, campaignId, payload, role);
            }
            else if (mappingp(record) &&
                record["status"] == "cancelled")
            {
                clearCampaignOwnerState(player, payload, campaignId,
                    role);
            }
            ret = payload + ([
                "id": campaignId,
                "status": record["status"],
                "revision": record["revision"],
                "effects applied": effectsApplied,
                "campaign role": role
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int campaignOrderIsAuthorized(object player,
    mapping record, mapping payload, string location, string campaignId,
    string role)
{
    string marker = role == "attacker" ?
        "active domain campaign" : "defending domain campaign";
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    return campaignRoleIsAuthorized(player, record, payload, location,
        role) && mappingp(holdings) && member(holdings, location) &&
        holdings[location][marker] == campaignId &&
        record["status"] == "active" && payload["phase"] == "orders";
}

/////////////////////////////////////////////////////////////////////////////
public nomask int commitConsentingDomainCampaignOrder(object player,
    string location, string campaignId, string role, string order,
    string roundId)
{
    int ret = 0;
    mapping record = getCampaignDataAccess()->loadSharedCampaign(
        campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;
    int legalOrder = role == "attacker" ?
        member(({ "assault", "withdraw" }), order) >= 0 :
        role == "defender" && order == "hold";
    int currentRound = mappingp(payload) &&
        (!stringp(roundId) || payload["round id"] == roundId);

    if (legalOrder && currentRound &&
        campaignOrderIsAuthorized(player, record, payload, location,
            campaignId, role) &&
        time() < payload["deadline"] &&
        !(role == "attacker" ? member(payload, "order") :
            member(payload, "defender order")))
    {
        mapping updated = 0;
        mapping nextPayload = role == "attacker" ?
            payload + ([
                "order": order,
                "order committed by": campaignOwnerIdentity(player),
                "order committed at": time()
            ]) :
            payload + ([
                "defender order": order,
                "defender ready by": campaignOwnerIdentity(player),
                "defender ready at": time()
            ]);

        mixed failure = catch(updated =
            getCampaignDataAccess()->compareAndSwapSharedCampaign(
                campaignId, record["revision"], "active",
                nextPayload); nolog);
        ret = !failure && mappingp(updated) &&
            (role == "attacker" ?
                updated["payload"]["order"] == order :
                updated["payload"]["defender order"] == order);
        if (ret && role == "attacker" && order == "withdraw")
        {
            ret = cancelConsentingCampaign(updated,
                updated["payload"], campaignId);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyPvpCampaignValue(mixed value)
{
    mixed ret = value;
    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key in m_indices(value))
        {
            ret[key] = copyPvpCampaignValue(value[key]);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyPvpCampaignValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyPvpCampaignEdge(object defender,
    mapping holdings, mapping payload)
{
    int ret = 0;
    string location = payload["defender holding"];
    mapping edge = payload["target edge"];
    object region = defender->getDomainRegion(location);

    if (campaignEdgeIsTargetable(region, edge))
    {
        int open = edge["edge action"] == "breach";
        mixed failure = catch(region->setDomainEdge(edge["segment"],
            edge["direction"], open); nolog);
        if (!failure)
        {
            string key = edge["segment"] + ":" + edge["direction"];
            string field = open ? "campaign breached edges" :
                "campaign damaged edges";
            if (!mappingp(holdings[location][field]))
            {
                holdings[location][field] = ([]);
            }
            holdings[location][field][key] = edge + ([]);
            holdings[location]["topology revision"] =
                to_int(holdings[location]["topology revision"]) + 1;
            defender->setDomainRegionRevisionForService(location,
                holdings[location]["topology revision"]);
            object service = getService("domain");
            if (objectp(service))
            {
                service->damageFixedEmplacementsAtSegment(defender,
                    holdings, location, edge["segment"], 25);
                service->damageDomainStructuresAtSegment(defender,
                    holdings, location, edge["segment"], 25);
            }
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyConsentingCampaignOutcome(object player,
    mapping holdings, string campaignId, mapping payload, string role)
{
    int ret = 0;
    string location = role == "attacker" ?
        payload["attacker holding"] : payload["defender holding"];
    string unitId = payload[role + " unit id"];
    string roundId = payload["round id"];
    mapping unit = campaignUnit(player, location, unitId);
    mapping applied = mappingp(holdings[location]["applied campaigns"]) ?
        holdings[location]["applied campaigns"] : ([]);
    mapping result = payload["result"];
    mapping snapshot = copyPvpCampaignValue(holdings[location]);
    object service = getService("domain");
    int valid = mappingp(result) && mappingp(unit) &&
        member(holdings, location) && objectp(service) &&
        mappingp(result[role + " casualties"]) &&
        member(result[role + " casualties"], unitId);

    if (valid && member(applied, roundId))
    {
        ret = 1;
    }
    else if (valid && unit["status"] == "mustered" &&
        unit["deployment"] == "campaign:" + campaignId)
    {
        int lost = result[role + " casualties"][unitId];
        unit["strength"] = max(({ 0, unit["strength"] - lost }));
        if (unit["strength"] > 0)
        {
            int providerActive =
                (!member(unit, "provider active") ||
                    unit["provider active"]) &&
                service->isCommittedDomainUnitProvider(holdings,
                    location, unit["return station"]);
            unit["station"] = providerActive ?
                unit["return station"] + ([]) : 0;
            unit["status"] = providerActive ?
                "stationed" : "unavailable";
        }
        else
        {
            unit["station"] = 0;
            unit["status"] = "destroyed";
        }
        unit["return station"] = 0;
        unit["deployment"] = 0;
        mapping roster =
            player->getDomainUnitRosterForService(location);
        roster["revision"]++;
        if (role == "defender" && result["breach"] &&
            !applyPvpCampaignEdge(player, holdings, payload))
        {
            holdings[location] = snapshot;
            ret = 0;
        }
        else
        {
            if (!mappingp(holdings[location]["applied campaigns"]))
            {
                holdings[location]["applied campaigns"] = ([]);
            }
            holdings[location]["applied campaigns"][roundId] = 1;
            holdings[location][role == "attacker" ?
                "last domain campaign" : "last defending campaign"] =
                campaignId;
            m_delete(holdings[location], role == "attacker" ?
                "active domain campaign" : "defending domain campaign");
            ret = player->saveDomainCampaignSnapshotForService();
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping resolveConsentingCampaign(mapping record,
    mapping payload, string campaignId)
{
    mapping ret = 0;
    string attackerId = payload["attacker unit id"];
    string defenderId = payload["defender unit id"];
    mapping attackerSnapshot = payload["attacker unit"];
    mapping defenderSnapshot = payload["defender unit"];
    object service = getService("domain");
    mapping edge = payload["target edge"];
    mapping attackerBlueprint = 0;
    mapping defenderBlueprint = 0;
    int valid = mappingp(record) && mappingp(payload) &&
        record["status"] == "active" && payload["phase"] == "orders" &&
        payload["order"] == "assault" &&
        payload["defender order"] == "hold" &&
        stringp(attackerId) && stringp(defenderId) &&
        mappingp(attackerSnapshot) && mappingp(defenderSnapshot) &&
        intp(attackerSnapshot["strength"]) &&
        attackerSnapshot["strength"] > 0 &&
        intp(defenderSnapshot["strength"]) &&
        defenderSnapshot["strength"] > 0 &&
        mappingp(edge) && stringp(edge["segment"]) &&
        stringp(edge["direction"]) &&
        member(({ "breach", "damage" }), edge["edge action"]) >= 0 &&
        objectp(service);

    if (valid)
    {
        attackerBlueprint = service->getTroopBlueprint(
            attackerSnapshot["troop type"]);
        defenderBlueprint = service->getTroopBlueprint(
            defenderSnapshot["troop type"]);
        valid = mappingp(attackerBlueprint) &&
            mappingp(defenderBlueprint) &&
            intp(attackerBlueprint["ground attack"]) &&
            intp(defenderBlueprint["defense"]) &&
            intp(defenderSnapshot["strength"]) &&
            intp(payload["fixed emplacement defense"]);
    }

    if (valid)
    {
        int attackerAttackBonus =
            payload["attacker attack bonus"] +
            payload["attacker commander bonus"];
        int defenderDefenseBonus =
            payload["defender defense bonus"] +
            payload["defender commander bonus"];
        int attackPower = to_int(attackerSnapshot["strength"] *
            attackerBlueprint["ground attack"] *
            (100.0 + attackerAttackBonus) / 100.0);
        int defensePower = to_int(defenderSnapshot["strength"] *
            defenderBlueprint["defense"] *
            (100.0 + defenderDefenseBonus) / 100.0) +
            to_int(payload["fixed emplacement defense"]);
        int breach = attackPower > defensePower;
        mapping result = ([
            "order": "assault",
            "success": breach,
            "breach": breach,
            "round": payload["round"],
            "round id": payload["round id"],
            "campaign complete": 1,
            "attacker unit id": attackerId,
            "defender unit id": defenderId,
            "objective": breach ?
                (edge["edge action"] == "breach" ?
                    "The assault opens the designated gate." :
                    "The assault closes the mapped edge.") :
                "The defenders hold the mapped edge.",
            "attack power": attackPower,
            "defense power": defensePower,
            "target edge": edge + ([]),
            "attacker casualties": ([ attackerId:
                min(({ attackerSnapshot["strength"], 1 + !breach })) ]),
            "defender casualties": ([ defenderId:
                min(({ defenderSnapshot["strength"], 1 })) ])
        ]);
        mapping results = mappingp(payload["round results"]) ?
            payload["round results"] + ([]) : ([]);
        results[payload["round id"]] = result + ([]);
        mapping resolved = payload + ([
            "phase": "resolved",
            "round results": results,
            "last round id": payload["round id"],
            "last round result": result + ([]),
            "result": result
        ]);
        mapping committed = 0;
        mixed failure = catch(committed =
            getCampaignDataAccess()->compareAndSwapSharedCampaign(
                campaignId, record["revision"], "completed",
                resolved); nolog);

        if (!failure && mappingp(committed) &&
            committed["status"] == "completed")
        {
            ret = committed;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolveConsentingPlayerDomainCampaign(
    object player, string location, string campaignId, string roundId)
{
    mapping ret = 0;
    mapping record = getCampaignDataAccess()->loadSharedCampaign(
        campaignId);
    mapping payload = mappingp(record) ? record["payload"] : 0;
    string role = mappingp(payload) &&
        payload["attacker holding"] == location ? "attacker" : "defender";

    if (campaignRoleIsAuthorized(player, record, payload, location, role) &&
        (!stringp(roundId) || payload["round id"] == roundId))
    {
        if (record["status"] == "active" &&
            payload["phase"] == "orders")
        {
            reconcileCampaignDeadline(record, payload, campaignId);
            record = getCampaignDataAccess()->loadSharedCampaign(
                campaignId);
            payload = mappingp(record) ? record["payload"] : 0;
        }
        if (mappingp(record) && record["status"] == "active" &&
            payload["phase"] == "orders" &&
            payload["order"] == "assault" &&
            payload["defender order"] == "hold" &&
            (time() >= payload["deadline"] ||
                member(payload, "defender order")))
        {
            mapping resolved = resolveConsentingCampaign(record, payload,
                campaignId);
            if (mappingp(resolved))
            {
                record = resolved;
                payload = resolved["payload"];
            }
        }

        if (mappingp(record) && record["status"] == "completed" &&
            mappingp(payload["result"]))
        {
            if (applyConsentingCampaignOutcome(player,
                player->getDomainHoldingsForService(), campaignId, payload,
                role))
            {
                ret = payload["result"];
            }
        }
    }
    return ret;
}


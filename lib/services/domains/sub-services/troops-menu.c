//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int appendMenuEntry(mapping ret, mapping entry, int counter)
{
    ret[to_string(counter)] = entry;
    return counter + 1;
}

private nomask int addDomainCampaignOrderOption(mapping ret,
    mapping domainCampaign, string order, int counter)
{
    counter = appendMenuEntry(ret, ([
        "name": order == "assault" ? "Commit assault order" :
            "Commit withdrawal order",
        "type": "campaign-domain-order",
        "campaign": domainCampaign["id"],
        "round id": domainCampaign["round id"],
        "order": order,
        "description": order == "assault" ?
            "Commit to assault the mapped defense edge. This order cannot "
                "be changed after it is saved.\n" :
            "Commit to withdraw before the assault. This ends the campaign "
                "without casualties or map changes.\n",
        "canShow": 1
    ]), counter);
    return counter;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addDomainCampaignDefenseOrderOption(mapping ret,
    mapping domainCampaign, int counter)
{
    counter = appendMenuEntry(ret, ([
        "name": "Commit defensive hold order",
        "type": "campaign-domain-defense-order",
        "campaign": domainCampaign["id"],
        "round id": domainCampaign["round id"],
        "order": "hold",
        "description": "Hold the mapped defense edge. This readies the "
            "defenders for the committed assault and cannot be changed.\n",
        "canShow": 1
    ]), counter);
    return counter;
}

private nomask int addDomainCampaignMenu(mapping ret, mapping domainCampaign,
    int counter)
{
    int campaignActive = domainCampaign["status"] == "active";
    int domainCampaignActive = campaignActive ||
        (domainCampaign["status"] == "completed" &&
            !domainCampaign["effects applied"]);
    int domainCampaignAttacking = domainCampaignActive &&
        domainCampaign["campaign role"] == "attacker";
    int domainCampaignDefending = domainCampaignActive &&
        domainCampaign["campaign role"] == "defender";
    string targetType =
        mappingp(domainCampaign["target edge"]) &&
        domainCampaign["target edge"]["edge action"] == "breach" ?
        "designated gate" : "open edge";

    if (domainCampaignAttacking)
    {
        if (campaignActive && !stringp(domainCampaign["order"]))
        {
            string description = sprintf("Attacker: %s; defender: %s.\n"
                "Round %d. Target %s: %s %s to %s.\n"
                "Commit an assault or withdraw before resolution.\n",
                domainCampaign["attacker holding"],
                domainCampaign["defender holding"],
                to_int(domainCampaign["round"]),
                targetType,
                domainCampaign["target edge"]["segment"],
                domainCampaign["target edge"]["direction"],
                domainCampaign["target edge"]["destination"]);
            if (mappingp(domainCampaign["last round result"]))
            {
                description += sprintf("Previous round: %s\n",
                    domainCampaign["last round result"]["objective"]);
            }
            counter = appendMenuEntry(ret, ([
                "name": "Choose campaign order",
                "type": "campaign",
                "campaign": domainCampaign["id"],
                "description": description,
                "canShow": 1
            ]), counter);
            counter = addDomainCampaignOrderOption(ret, domainCampaign,
                "assault", counter);
            counter = addDomainCampaignOrderOption(ret, domainCampaign,
                "withdraw", counter);
        }
        else if (campaignActive &&
            domainCampaign["order"] == "assault" &&
            !stringp(domainCampaign["defender order"]))
        {
            counter = appendMenuEntry(ret, ([
                "name": "Awaiting defender readiness",
                "type": "campaign",
                "campaign": domainCampaign["id"],
                "description": "The defender must commit a hold order "
                    "before the assault can resolve.\n",
                "canShow": 1
            ]), counter);
        }
        else
        {
            counter = appendMenuEntry(ret, ([
                "name": campaignActive ? "Resolve same-player campaign" :
                    "Retry campaign outcome recovery",
                "type": "campaign-domain-resolve",
                "campaign": domainCampaign["id"],
                "round id": domainCampaign["round id"],
                "description": sprintf("Attacker: %s; defender: %s.\n"
                    "Target %s: %s %s to %s.\nOrder: %s.\n",
                    domainCampaign["attacker holding"],
                    domainCampaign["defender holding"],
                    targetType,
                    domainCampaign["target edge"]["segment"],
                    domainCampaign["target edge"]["direction"],
                    domainCampaign["target edge"]["destination"],
                    stringp(domainCampaign["order"]) ?
                        domainCampaign["order"] : "unavailable"),
                "canShow": 1
            ]), counter);
        }
    }
    else if (domainCampaignDefending)
    {
        if (campaignActive &&
            domainCampaign["order"] == "assault" &&
            !stringp(domainCampaign["defender order"]))
        {
            counter = appendMenuEntry(ret, ([
                "name": "Prepare the defense",
                "type": "campaign",
                "campaign": domainCampaign["id"],
                "description": sprintf("This holding is defending against "
                    "%s. Commit a hold order to ready the defenders.\n",
                    domainCampaign["attacker holding"]),
                "canShow": 1
            ]), counter);
            counter = addDomainCampaignDefenseOrderOption(ret,
                domainCampaign, counter);
        }
        else
        {
            counter = appendMenuEntry(ret, ([
                "name": "Inspect incoming same-player campaign",
                "type": "campaign",
                "campaign": domainCampaign["id"],
                "description": sprintf("This holding is defending against "
                    "%s. Resolve the campaign from the attacker holding.\n",
                    domainCampaign["attacker holding"]),
                "canShow": 1
            ]), counter);
        }
    }
    return counter;
}

private nomask int addCampaignStatusMenu(mapping ret, mapping campaign,
    string campaignId, int campaignActive, int counter)
{
    if (campaignActive)
    {
        string campaignTarget =
            campaign["target"] == "raider-frontier" ?
                "the Raider Frontier Enclave" : "the raider blockade";
        counter = appendMenuEntry(ret, ([
            "name": "Inspect current campaign",
            "type": "campaign",
            "campaign": campaignId,
            "description": sprintf(
                "Round %d: %s. Orders committed: %d of %d.\n",
                campaign["round"], campaign["objective"],
                sizeof(campaign["orders"]),
                sizeof(campaign["participating units"])),
            "target": campaignTarget,
            "canShow": 1
        ]), counter);
    }
    else if (mappingp(campaign) && campaign["status"] == "resolved")
    {
        counter = appendMenuEntry(ret, ([
            "name": "Review last NPC campaign result",
            "type": "campaign",
            "campaign": campaignId,
            "description": mappingp(campaign["result"]) ?
                campaign["result"]["objective"] :
                "The last campaign has no recorded result.",
            "canShow": 1
        ]), counter);
    }
    return counter;
}

private nomask int addProviderWarnings(mapping ret, object user,
    string location, int counter)
{
    mapping providerIssues =
        user->getDomainUnitProviderGrantIssues(location);
    foreach (string constructionId, mapping issue in providerIssues)
    {
        mapping provider = issue["provider"];
        counter = appendMenuEntry(ret, ([
            "name": sprintf("Unresolved troops: %s", provider["blueprint"]),
            "type": "provider-warning",
            "description": sprintf("No troops were granted from %s "
                "(%s). Unresolved catalog types: %s.\n",
                provider["blueprint"], provider["section"],
                implode(issue["unresolved types"], ", ")),
            "canShow": 1
        ]), counter);
    }
    return counter;
}

private nomask string getTroopName(mapping unit)
{
    mapping blueprint =
        member(TroopBlueprints, unit["troop type"]) &&
        mappingp(TroopBlueprints[unit["troop type"]]) ?
        TroopBlueprints[unit["troop type"]] : 0;
    return mappingp(blueprint) ? blueprint["name"] : unit["troop type"];
}

private nomask int addUnitSummary(mapping ret, mapping unit, string unitId,
    string troopName, string providerName, string stationName,
    string commanderName, int counter)
{
    counter = appendMenuEntry(ret, ([
        "name": sprintf("%s (%d) - %s", troopName,
            to_int(unit["strength"]), unit["status"]),
        "type": "unit",
        "unit id": unitId,
        "description": sprintf(
            "%s has strength %d and status %s.\n"
            "Home provider: %s.\n"
            "Current station: %s.\n"
            "Commander: %s.\n",
            troopName, to_int(unit["strength"]), unit["status"],
            providerName, stationName, commanderName),
        "canShow": 1
    ]), counter);
    return counter;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addUnitCommanderOptions(mapping ret, object user,
    string location, mapping unit, string unitId, string troopName,
    int counter)
{
    string commanderId = unit["commander id"];
    object commander = stringp(commanderId) ?
        user->getHenchmanById(commanderId) : 0;
    object domain = getService("domain");

    if (stringp(commanderId))
    {
        string commanderName = objectp(commander) ?
            domain->getHenchmanDisplayName(commander) : "unavailable";
        counter = appendMenuEntry(ret, ([
            "name": sprintf("Release commander from %s", troopName),
            "type": "release-unit-commander",
            "unit id": unitId,
            "description": sprintf("Remove %s as commander of %s.\n",
                commanderName, troopName),
            "canShow": 1
        ]), counter);
    }

    mapping henchmen = user->getDomainHenchmenForService();
    mapping localHenchmen = mappingp(henchmen) &&
        mappingp(henchmen[location]) ? henchmen[location] : ([]);
    string *rosterIds = sort_array(m_indices(localHenchmen),
        (: $1 < $2 :));
    foreach (string rosterId in rosterIds)
    {
        if (domain->canAssignDomainUnitCommanderForPlayer(user, location,
            unitId, rosterId))
        {
            object worker = localHenchmen[rosterId];
            string name = domain->getHenchmanDisplayName(worker);
            counter = appendMenuEntry(ret, ([
                "name": sprintf("Assign %s as commander of %s", name,
                    troopName),
                "type": "assign-unit-commander",
                "unit id": unitId,
                "roster id": rosterId,
                "description": sprintf(
                    "%s will command %s from this holding.\n",
                    name, troopName),
                "canShow": 1
            ]), counter);
        }
    }
    return counter;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addUnitStationOptions(mapping ret, object user,
    object service, string location, mapping unit, string unitId,
    string troopName, int counter)
{
    mapping *stations = service->getDomainUnitStationChoicesForPlayer(user,
        location, unitId);

    foreach (mapping choice in stations)
    {
        mapping station = choice["station"];
        string stationName = sprintf("%s (%s)", station["blueprint"],
            station["section"]);
        counter = appendMenuEntry(ret, ([
            "name": sprintf("Station %s at %s", troopName, stationName),
            "type": "station-unit",
            "unit id": unitId,
            "station": station,
            "description": sprintf(
                "Assign %s (strength %d) to %s. Available capacity before "
                "assignment: %d of %d.\n", troopName, unit["strength"],
                stationName, choice["remaining capacity"],
                choice["capacity"]),
            "canShow": 1
        ]), counter);
    }
    return counter;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addEquipmentFacilityStaffOptions(mapping ret, object user,
    string location, int counter)
{
    object service = getService("domain");
    mapping facilities =
        service->getDomainTroopEquipmentFacilitiesForPlayer(user, location);
    mapping staff = user->getHenchmen("all", location);
    string *references = sort_array(m_indices(facilities),
        (: $1 < $2 :));

    foreach (string reference in references)
    {
        mapping facility = facilities[reference];
        string assignedId = 0;
        object assignedWorker = 0;

        foreach (string rosterId, object worker in staff)
        {
            mapping assignment = objectp(worker) ?
                worker->dutyAssignment() : 0;
            if (mappingp(assignment) &&
                assignment["duty"] == "troop equipment facility" &&
                assignment["reference"] == reference)
            {
                assignedId = rosterId;
                assignedWorker = worker;
            }
        }

        if (objectp(assignedWorker))
        {
            counter = appendMenuEntry(ret, ([
                "name": sprintf("Release %s from the %s",
                    service->getHenchmanDisplayName(assignedWorker),
                    facility["profession"]),
                "type": "release-equipment-facility-staff",
                "roster id": assignedId,
                "facility reference": reference,
                "description": sprintf("Release %s from the %s in %s.\n",
                    service->getHenchmanDisplayName(assignedWorker),
                    facility["profession"], facility["element"]),
                "canShow": 1
            ]), counter);
        }
        else
        {
            foreach (string rosterId, object worker in staff)
            {
                mapping assignment = objectp(worker) ?
                    worker->dutyAssignment() : 0;
                if (objectp(worker) &&
                    worker->type() == facility["profession"] &&
                    worker->activity() == "idle" &&
                    !mappingp(assignment) &&
                    worker->getSkill(facility["skill"]) >= 10 &&
                    !worker->isHirelingExpired())
                {
                    counter = appendMenuEntry(ret, ([
                        "name": sprintf("Assign %s to the %s",
                            service->getHenchmanDisplayName(worker),
                            facility["profession"]),
                        "type": "assign-equipment-facility-staff",
                        "roster id": rosterId,
                        "facility reference": reference,
                        "description": sprintf("Assign %s to the completed "
                            "%s facility in %s. This reserves the worker "
                            "for troop equipment production.\n",
                            service->getHenchmanDisplayName(worker),
                            facility["profession"], facility["element"]),
                        "canShow": 1
                    ]), counter);
                }
            }
        }
    }

    foreach (string rosterId, object worker in staff)
    {
        mapping assignment = objectp(worker) ?
            worker->dutyAssignment() : 0;
        string reference = mappingp(assignment) ?
            assignment["reference"] : 0;
        if (mappingp(assignment) &&
            assignment["duty"] == "troop equipment facility" &&
            !member(facilities, reference))
        {
            counter = appendMenuEntry(ret, ([
                "name": sprintf("Release %s from an unavailable facility",
                    service->getHenchmanDisplayName(worker)),
                "type": "release-equipment-facility-staff",
                "roster id": rosterId,
                "facility reference": reference,
                "description": sprintf("Release %s from its unavailable "
                    "troop equipment facility assignment.\n",
                    service->getHenchmanDisplayName(worker)),
                "canShow": 1
            ]), counter);
        }
    }
    return counter;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addEquipmentOptions(mapping ret, mapping unit,
    string unitId, int counter)
{
    object service = getService("domain");
    mapping profile = service->getDomainUnitEquipmentProfile(
        unit["troop type"]);

    if (unit["status"] == "stationed" && mappingp(profile))
    {
        foreach (string material in m_indices(profile["material choices"]))
        {
            mapping materials = profile["material choices"][material];
            counter = appendMenuEntry(ret, ([
                "name": sprintf("Equip with %s", material),
                "type": "equip-unit-material",
                "unit id": unitId,
                "material": material,
                "description": sprintf("Equip every soldier in this unit "
                    "with a %s made from %s and %s made from %s. The "
                    "completed weaponsmith and armorer, qualified staff, "
                    "and full storehouse recipe are required.\n",
                    profile["weapon recipe"], materials["weapon"],
                    profile["armor recipe"], materials["armor"]),
                "canShow": 1
            ]), counter);
        }
    }
    return counter;
}

private nomask int addCampaignOrderOption(mapping ret, string campaignId,
    string unitId, string troopName, string order, string description,
    int counter)
{
    counter = appendMenuEntry(ret, ([
        "name": sprintf("Commit %s order for %s", order, troopName),
        "type": "campaign-order",
        "campaign": campaignId,
        "unit id": unitId,
        "order": order,
        "description": description,
        "canShow": 1
    ]), counter);
    return counter;
}

private nomask int addCampaignOrderOptions(mapping ret, mapping campaign,
    string campaignId, string unitId, string troopName, int counter)
{
    if (member(campaign["orders"], unitId))
    {
        counter = appendMenuEntry(ret, ([
            "name": sprintf("%s order committed: %s",
                troopName, campaign["orders"][unitId]),
            "type": "campaign",
            "campaign": campaignId,
            "description": sprintf(
                "%s has committed a %s order for round %d.\n",
                troopName, campaign["orders"][unitId], campaign["round"]),
            "canShow": 1
        ]), counter);
    }
    else
    {
        counter = addCampaignOrderOption(ret, campaignId, unitId, troopName,
            "attack", sprintf("%s will attack the campaign target.\n",
                troopName), counter);
        counter = addCampaignOrderOption(ret, campaignId, unitId, troopName,
            "guard", sprintf("%s will guard the campaign force.\n",
                troopName), counter);
        counter = addCampaignOrderOption(ret, campaignId, unitId, troopName,
            "retreat", sprintf("%s will withdraw from the campaign.\n",
                troopName), counter);
    }
    return counter;
}

private nomask int addEnclaveCampaignOption(mapping ret, object user,
    object campaignService, string location, string unitId, int counter)
{
    mapping enclaveTarget =
        campaignService->getPlayerNpcEnclaveCampaignTarget(
            user->getDomainHoldingsForService(), location, unitId,
            user->getDomainUnitRosterForService(location));

    if (mappingp(enclaveTarget))
    {
        counter = appendMenuEntry(ret, ([
            "name": sprintf("Campaign against %s",
                enclaveTarget["display name"]),
            "type": "campaign-enclave-start",
            "unit id": unitId,
            "target": enclaveTarget["target"],
            "target name": enclaveTarget["display name"],
            "description": sprintf(
                "%s: %d defenders remain. The authored map is %s.\n",
                enclaveTarget["display name"], enclaveTarget["defenders"],
                enclaveTarget["map description"]),
            "canShow": 1
        ]), counter);
    }
    return counter;
}

private nomask int addDomainCampaignOptions(mapping ret, object user,
    object campaignService, string location, string unitId, string troopName,
    int counter)
{
    mapping campaignTargets =
        campaignService->getPlayerDomainCampaignTargets(user,
            user->getDomainHoldingsForService(), location, unitId);
    foreach (string defenderLocation in m_indices(campaignTargets))
    {
        mapping target = campaignTargets[defenderLocation];
        mapping *edges = pointerp(target["target edges"]) ?
            target["target edges"] : ({ target["target edge"] });

        foreach (mapping edge in edges)
        {
            if (mappingp(edge))
            {
                string action = edge["edge action"] == "breach" ?
                    "Breach" : "Assault";
                string objective = edge["edge action"] == "breach" ?
                    "the designated gate" : "the mapped defense edge";
                counter = appendMenuEntry(ret, ([
                    "name": sprintf("%s %s at %s %s", action,
                        defenderLocation, edge["segment"],
                        edge["direction"]),
                    "type": "campaign-domain-start",
                    "unit id": unitId,
                    "defender holding": defenderLocation,
                    "target edge": edge,
                    "description": sprintf("Send %s against %s at %s, "
                        "segment %s, %s edge.\n", troopName,
                        defenderLocation, objective, edge["segment"],
                        edge["direction"]),
                    "canShow": 1
                ]), counter);
            }
        }
    }
    return counter;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addConsentingCampaignOptions(mapping ret, object user,
    object campaignService, string location, string unitId,
    string troopName, int counter)
{
    mapping targets = campaignService->
        getConsentingDomainCampaignTargets(user, location, unitId);

    foreach (string key in m_indices(targets))
    {
        mapping target = targets[key];
        mapping edge = target["target edge"];
        counter = appendMenuEntry(ret, ([
            "name": sprintf("Propose campaign to %s at %s %s",
                capitalize(target["defender owner"]),
                edge["segment"], edge["direction"]),
            "type": "campaign-domain-propose",
            "unit id": unitId,
            "defender owner": target["defender owner"],
            "defender holding": target["defender holding"],
            "target edge": edge,
            "description": sprintf(
                "Propose a campaign with %s against %s, targeting "
                "the mapped edge at %s %s. The defender must accept "
                "before either force is committed.\n",
                troopName, target["defender holding"], edge["segment"],
                edge["direction"]),
            "canShow": 1
        ]), counter);
    }
    return counter;
}

private nomask int addExpeditionOptions(mapping ret, object user,
    object campaignService, string location, string unitId,
    string troopName, string stationName, int counter)
{
    counter = appendMenuEntry(ret, ([
        "name": sprintf("Muster %s for an expedition", troopName),
        "type": "muster",
        "unit id": unitId,
        "description": sprintf("Deploy %s from %s.", troopName, stationName),
        "canShow": 1
    ]), counter);
    counter = addEnclaveCampaignOption(ret, user, campaignService, location,
        unitId, counter);
    counter = addDomainCampaignOptions(ret, user, campaignService, location,
        unitId, troopName, counter);
    counter = addConsentingCampaignOptions(ret, user, campaignService,
        location, unitId, troopName, counter);
    return counter;
}

private nomask int addUnitStateOptions(mapping ret, object user,
    object campaignService, string location, mapping campaign,
    string campaignId, int campaignActive, int domainCampaignActive,
    mapping unit, string unitId, string troopName, string stationName,
    int counter)
{
    if (campaignActive &&
        member(campaign["participating units"], unitId) >= 0 &&
        unit["status"] == "mustered")
    {
        counter = addCampaignOrderOptions(ret, campaign, campaignId, unitId,
            troopName, counter);
    }
    else if (!campaignActive && !domainCampaignActive &&
        unit["status"] == "stationed" &&
        (!member(unit, "provider active") || unit["provider active"]))
    {
        counter = addExpeditionOptions(ret, user, campaignService, location,
            unitId, troopName, stationName, counter);
    }
    else if (!campaignActive && !domainCampaignActive &&
        unit["status"] == "mustered" && stringp(unit["deployment"]))
    {
        counter = appendMenuEntry(ret, ([
            "name": sprintf("Recall %s from expedition", troopName),
            "type": "recall",
            "unit id": unitId,
            "deployment": unit["deployment"],
            "description": sprintf("Return %s to its home station.",
                troopName),
            "canShow": 1
        ]), counter);
    }
    return counter;
}

private nomask int addUnitMenuEntry(mapping ret, object user,
    object campaignService, string location, mapping campaign,
    string campaignId, int campaignActive, int domainCampaignActive,
    mapping unit, string unitId, int counter)
{
    if (mappingp(unit) && stringp(unit["troop type"]))
    {
        string troopName = getTroopName(unit);
        mapping provider = unit["home provider"];
        mapping station = unit["station"];
        string providerName = mappingp(provider) ?
            sprintf("%s (%s)", provider["blueprint"], provider["section"]) :
            "unknown";
        string stationName = mappingp(station) ?
            station["section"] : "unassigned";
        object commander = stringp(unit["commander id"]) ?
            user->getHenchmanById(unit["commander id"]) : 0;
        string commanderName = stringp(unit["commander id"]) ?
            (objectp(commander) ?
                campaignService->getHenchmanDisplayName(commander) :
                "unavailable") : "none";

        counter = addUnitSummary(ret, unit, unitId, troopName, providerName,
            stationName, commanderName, counter);
        counter = addUnitStateOptions(ret, user, campaignService, location,
            campaign, campaignId, campaignActive, domainCampaignActive, unit,
            unitId, troopName, stationName, counter);
        counter = addEquipmentOptions(ret, unit, unitId, counter);
        counter = addUnitStationOptions(ret, user, campaignService, location,
            unit, unitId, troopName, counter);
        counter = addUnitCommanderOptions(ret, user, location, unit, unitId,
            troopName, counter);
    }
    return counter;
}

private nomask int addRosterUnitMenu(mapping ret, object user,
    object campaignService, string location, mapping roster,
    mapping campaign, mapping domainCampaign, string campaignId,
    int campaignActive, int counter)
{
    int domainCampaignActive = mappingp(domainCampaign) &&
        (domainCampaign["status"] == "active" ||
            (domainCampaign["status"] == "completed" &&
                !domainCampaign["effects applied"]));
    string *unitIds = sort_array(m_indices(roster), (: $1 < $2 :));
    foreach (string unitId in unitIds)
    {
        counter = addUnitMenuEntry(ret, user, campaignService, location,
            campaign, campaignId, campaignActive, domainCampaignActive,
            roster[unitId], unitId, counter);
    }
    return counter;
}

private nomask int addCampaignResolveMenu(mapping ret, mapping campaign,
    string campaignId, int counter)
{
    counter = appendMenuEntry(ret, ([
        "name": "Resolve campaign round",
        "type": "campaign-resolve",
        "campaign": campaignId,
        "round id": campaign["round id"],
        "description": "Resolve the committed orders for this campaign "
            "round against its current target.\n",
        "canShow": 1
    ]), counter);
    return counter;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addConsentingCampaignMenu(mapping ret,
    mapping campaign, int counter)
{
    if (campaign["status"] == "active" &&
        campaign["phase"] == "orders")
    {
        if (campaign["campaign role"] == "attacker" &&
            !member(campaign, "order"))
        {
            counter = appendMenuEntry(ret, ([
                "name": "Commit assault order",
                "type": "pvp-campaign-order",
                "campaign": campaign["id"],
                "round id": campaign["round id"],
                "role": "attacker",
                "order": "assault",
                "description": sprintf("Commit an assault against "
                    "%s. The order must be committed by %s.\n",
                    campaign["defender holding"], ctime(campaign["deadline"])),
                "canShow": 1
            ]), counter);
            counter = appendMenuEntry(ret, ([
                "name": "Withdraw from campaign",
                "type": "pvp-campaign-order",
                "campaign": campaign["id"],
                "round id": campaign["round id"],
                "role": "attacker",
                "order": "withdraw",
                "description": "Withdraw and release both committed "
                    "forces without changing the map.\n",
                "canShow": 1
            ]), counter);
        }
        else if (campaign["campaign role"] == "defender" &&
            !member(campaign, "defender order"))
        {
            counter = appendMenuEntry(ret, ([
                "name": "Commit standing hold order",
                "type": "pvp-campaign-order",
                "campaign": campaign["id"],
                "round id": campaign["round id"],
                "role": "defender",
                "order": "hold",
                "description": sprintf("Commit to hold the mapped edge. "
                    "If you do not submit an order before %s, this "
                    "standing hold will be used.\n",
                    ctime(campaign["deadline"])),
                "canShow": 1
            ]), counter);
        }
        if (campaign["order"] == "assault" &&
            campaign["defender order"] == "hold")
        {
            counter = appendMenuEntry(ret, ([
                "name": "Resolve domain campaign",
                "type": "pvp-campaign-resolve",
                "campaign": campaign["id"],
                "round id": campaign["round id"],
                "description": "Resolve the persisted orders against "
                    "the selected mapped edge.\n",
                "canShow": 1
            ]), counter);
        }
    }
    else if (campaign["status"] == "completed" &&
        !campaign["effects applied"])
    {
        counter = appendMenuEntry(ret, ([
            "name": "Retry campaign settlement",
            "type": "pvp-campaign-resolve",
            "campaign": campaign["id"],
            "round id": campaign["round id"],
            "description": "The result is persisted. Retry applying "
                "this owner's campaign outcome.\n",
            "canShow": 1
        ]), counter);
    }
    return counter;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int addCampaignInvitationOptions(mapping ret, object user,
    string location, object campaignService, int counter)
{
    mapping invitations =
        campaignService->getPlayerDomainCampaignInvitations(user, location);
    mapping holdings = user->getDomainHoldingsForService();
    mapping roster = user->getDomainUnitRoster(location);
    string *unitIds = mappingp(roster) ?
        sort_array(m_indices(roster), (: $1 < $2 :)) : ({});

    foreach (string campaignId in m_indices(invitations))
    {
        mapping invitation = invitations[campaignId];
        counter = appendMenuEntry(ret, ([
            "name": sprintf("Review campaign proposal from %s",
                capitalize(invitation["attacker owner"])),
            "type": "campaign-domain-invitation",
            "campaign": campaignId,
            "description": sprintf("%s proposes a campaign against %s "
                "at %s %s. Accepting commits the selected forces; "
                "declining has no combat effect.\n",
                capitalize(invitation["attacker owner"]), location,
                invitation["target edge"]["segment"],
                invitation["target edge"]["direction"]),
            "canShow": 1
        ]), counter);
        counter = appendMenuEntry(ret, ([
            "name": "Decline campaign proposal",
            "type": "campaign-domain-decline",
            "campaign": campaignId,
            "description": "Decline this proposal without committing "
                "either force.\n",
            "canShow": 1
        ]), counter);

        foreach (string unitId in unitIds)
        {
            if (campaignService->validDomainCampaignUnit(holdings,
                location, roster[unitId], "stationed") &&
                (!stringp(invitation["defender unit id"]) ||
                    invitation["defender unit id"] == unitId))
            {
                counter = appendMenuEntry(ret, ([
                    "name": sprintf("Accept with %s (%d)",
                        getTroopName(roster[unitId]),
                        roster[unitId]["strength"]),
                    "type": "campaign-domain-accept",
                    "campaign": campaignId,
                    "unit id": unitId,
                    "description": sprintf("Accept the proposal and "
                        "commit %s to defend the mapped edge.\n",
                        getTroopName(roster[unitId])),
                    "canShow": 1
                ]), counter);
            }
        }
    }
    return counter;
}

public nomask varargs mapping getTroopsMenu(object user, string location)
{
    mapping ret = ([]);
    if (objectp(user) && stringp(location) &&
        member(user->getPlayerHoldingLocations(), location) >= 0)
    {
        object campaignService = getService("domain");
        mapping roster = user->getDomainUnitRoster(location);
        mapping campaign = user->getActiveDomainCampaign(location);
        mapping consentingCampaign =
            campaignService->getConsentingPlayerDomainCampaign(user,
                location);
        mapping domainCampaign = mappingp(consentingCampaign) ?
            consentingCampaign :
            campaignService->getPlayerDomainCampaign(user,
                user->getDomainHoldingsForService(), location);
        string campaignId = mappingp(campaign) ? campaign["id"] : 0;
        int campaignActive = mappingp(campaign) &&
            campaign["status"] == "orders";
        int counter = 1;

        if (mappingp(domainCampaign))
        {
            counter = addDomainCampaignMenu(ret, domainCampaign, counter);
        }
        if (mappingp(consentingCampaign))
        {
            counter = addConsentingCampaignMenu(ret, consentingCampaign,
                counter);
        }
        counter = addCampaignInvitationOptions(ret, user, location,
            campaignService, counter);
        counter = addCampaignStatusMenu(ret, campaign, campaignId,
            campaignActive, counter);
        counter = addEquipmentFacilityStaffOptions(ret, user, location,
            counter);
        if (mappingp(roster))
        {
            counter = addProviderWarnings(ret, user, location, counter);
            counter = addRosterUnitMenu(ret, user, campaignService, location,
                roster, campaign, domainCampaign, campaignId, campaignActive,
                counter);
            if (campaignActive &&
                sizeof(campaign["orders"]) ==
                    sizeof(campaign["participating units"]))
            {
                counter = addCampaignResolveMenu(ret, campaign, campaignId,
                    counter);
            }
        }
    }
    return ret;
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/unit-provider-grants.c";

/////////////////////////////////////////////////////////////////////////////
private nomask string fixedEmplacementProviderKey(mapping provider)
{
    return sprintf("%s:%s:%s", provider["holding"], provider["section"],
        provider["blueprint"]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask string fixedEmplacementDutyReference(string providerKey)
{
    return "fixed emplacement crew:" + providerKey;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string fixedEmplacementSegment(string location,
    string section)
{
    string ret = 0;
    mapping locationData = member(Locations, location) ?
        Locations[location] : 0;
    mapping anchors = mappingp(locationData) &&
        mappingp(locationData["fixed emplacement segment anchors"]) ?
        locationData["fixed emplacement segment anchors"] : 0;

    if (mappingp(locationData) && mappingp(anchors) &&
        member(anchors, section) && stringp(anchors[section]) &&
        stringp(locationData["authored region"]))
    {
        string segment = anchors[section];
        int x = to_int(regreplace(segment, "x[0-9]+$", "", 1));
        int y = to_int(regreplace(segment, "^[0-9]+x", "", 1));
        object authoredRegion =
            load_object(locationData["authored region"]);
        mapping cell = objectp(authoredRegion) ?
            authoredRegion->coordinateToMapping(x, y) : 0;

        if (mappingp(cell) && cell["is placed"] &&
            objectp(cell["environment"]))
        {
            ret = segment;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping fixedEmplacementAssignments(mapping holding,
    string providerKey)
{
    mapping ret = ([]);
    mapping crews = mappingp(holding["fixed emplacement crews"]) ?
        holding["fixed emplacement crews"] : ([]);
    mapping record = mappingp(crews[providerKey]) ?
        crews[providerKey] : ([]);
    mapping assignedWorkers = mappingp(record["assigned workers"]) ?
        record["assigned workers"] : ([]);

    foreach (string role, mixed rosterIds in assignedWorkers)
    {
        if (pointerp(rosterIds))
        {
            ret[role] = rosterIds + ({});
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping fixedEmplacementProvider(mapping holdings,
    string location, string section, string selectedSection,
    mapping selection)
{
    mapping ret = 0;
    string blueprint = mappingp(selection) ? selection["selection"] : 0;
    mapping provider = ([
        "type": "domain section",
        "holding": location,
        "section": section,
        "blueprint": blueprint
    ]);
    mapping typedBlueprint = getFixedEmplacementBlueprint(blueprint);
    string segment = fixedEmplacementSegment(location, section);

    if (mappingp(holdings) && member(holdings, location) &&
        mappingp(typedBlueprint) && stringp(segment) &&
        isCommittedDomainUnitProvider(holdings, location, provider))
    {
        mapping project = holdings[location]["upgrades"][section];
        int condition = mappingp(selection) &&
            member(selection, "condition") &&
            intp(selection["condition"]) ? selection["condition"] : 100;

        if (condition < 0 || condition > 100)
        {
            condition = 0;
        }
        if (member(project, "condition") &&
            (!intp(project["condition"]) ||
                project["condition"] <= 0 ||
                project["condition"] > 100))
        {
            condition = 0;
        }
        if ((!member(project, "disabled") || !project["disabled"]) &&
            (!member(project, "active") || project["active"]))
        {
            string key = fixedEmplacementProviderKey(provider);
            ret = ([
                "provider": provider,
                "blueprint": typedBlueprint,
                "segment": segment,
                "selected section": selectedSection,
                "condition": condition,
                "provider key": key,
                "duty reference": fixedEmplacementDutyReference(key),
                "assigned workers": fixedEmplacementAssignments(
                    holdings[location], key)
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getCommittedFixedEmplacementProvidersForPlayer(
    object player, string location)
{
    mapping ret = ([]);
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        mappingp(holdings[location]["upgrades"]))
    {
        foreach (string section, mapping project
            in holdings[location]["upgrades"])
        {
            mapping selections = mappingp(project["selected sections"]) ?
                project["selected sections"] : ([]);
            foreach (string selectedSection, mapping selection in selections)
            {
                string blueprint = mappingp(selection) ?
                    selection["selection"] : 0;
                mapping provider = stringp(blueprint) ?
                    fixedEmplacementProvider(holdings, location, section,
                        selectedSection, selection) : 0;
                if (mappingp(provider))
                {
                    ret[provider["provider key"]] = provider;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getFixedEmplacementRepairMaterialsForPlayer(
    object player, string location, string providerKey)
{
    mapping ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping providers = getCommittedFixedEmplacementProvidersForPlayer(
        player, location);

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        mappingp(providers) && member(providers, providerKey))
    {
        mapping provider = providers[providerKey];
        if (provider["condition"] < 100)
        {
            string section = provider["provider"]["section"];
            string selectedSection = provider["selected section"];
            mapping project = holdings[location]["upgrades"][section];
            mapping selectedSections = mappingp(project) &&
                mappingp(project["selected sections"]) ?
                project["selected sections"] : 0;
            mapping selection = mappingp(selectedSections) &&
                member(selectedSections, selectedSection) ?
                selectedSections[selectedSection] : 0;
            object service = getService("domain");

            if (objectp(service) && mappingp(project) &&
                mappingp(selection))
            {
                ret = service->getSectionRepairMaterialRequirements(player,
                    project["name"], selectedSection, selection,
                    100 - provider["condition"]);
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int repairFixedEmplacementForPlayer(object player,
    string location, string providerKey)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping providers = getCommittedFixedEmplacementProvidersForPlayer(
        player, location);
    object service = getService("domain");

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        objectp(service) && mappingp(providers) &&
        member(providers, providerKey))
    {
        mapping provider = providers[providerKey];
        mapping requiredMaterials =
            getFixedEmplacementRepairMaterialsForPlayer(player, location,
                providerKey);

        if (provider["condition"] < 100 &&
            mappingp(requiredMaterials) && sizeof(requiredMaterials))
        {
            mapping consumption = service->consumeConstructionMaterials(
                player, location, requiredMaterials);

            if (mappingp(consumption))
            {
                string section = provider["provider"]["section"];
                string selectedSection = provider["selected section"];
                mapping project = holdings[location]["upgrades"][section];
                mapping selection =
                    project["selected sections"][selectedSection];
                int hadCondition = member(selection, "condition");
                int oldCondition = provider["condition"];
                selection["condition"] = 100;

                mixed saveFailure = catch(ret = player->persistPlayerState(
                    consumption["removed items"]); nolog);
                if (ret)
                {
                    service->destroyConsumedConstructionMaterials(
                        consumption);
                }
                else
                {
                    if (hadCondition)
                    {
                        selection["condition"] = oldCondition;
                    }
                    else
                    {
                        m_delete(selection, "condition");
                    }

                    if (!service->restoreConstructionMaterials(player,
                        consumption))
                    {
                        raise_error("Could not restore materials after a "
                            "failed fixed emplacement repair.\n");
                    }

                    int uncertainSave =
                        function_exists("domainProjectStartNeedsReconnect",
                            player) &&
                        player->domainProjectStartNeedsReconnect();
                    if (saveFailure && !uncertainSave)
                    {
                        raise_error(sprintf("Could not persist fixed "
                            "emplacement repair: %O\n", saveFailure));
                    }
                    if (uncertainSave)
                    {
                        ret = 2;
                    }
                }
            }
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int fixedEmplacementWorkerIsLocal(object player,
    mapping henchmen, string location, string rosterId, object worker)
{
    return objectp(player) && objectp(worker) &&
        mappingp(henchmen) && mappingp(henchmen[location]) &&
        stringp(rosterId) && member(henchmen[location], rosterId) &&
        henchmen[location][rosterId] == worker &&
        player->getHenchmanById(rosterId) == worker;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int fixedEmplacementWorkerIsAssigned(mapping holdings,
    string location, string rosterId)
{
    int ret = 0;
    mapping crews = mappingp(holdings[location]["fixed emplacement crews"]) ?
        holdings[location]["fixed emplacement crews"] : ([]);

    foreach (string providerKey, mapping record in crews)
    {
        mapping assigned = mappingp(record) &&
            mappingp(record["assigned workers"]) ?
            record["assigned workers"] : ([]);
        foreach (string role, mixed rosterIds in assigned)
        {
            if (pointerp(rosterIds) && member(rosterIds, rosterId) >= 0)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int fixedEmplacementCrewCanAcceptWorker(
    mapping holdings, object player, string location, string rosterId,
    object worker, string role, mapping provider)
{
    int ret = mappingp(provider) &&
        mappingp(provider["blueprint"]) &&
        mappingp(provider["blueprint"]["crew"]) &&
        intp(provider["blueprint"]["crew"][role]) &&
        provider["blueprint"]["crew"][role] > 0 &&
        fixedEmplacementWorkerIsLocal(player,
            player->getDomainHenchmenForService(), location, rosterId,
            worker) &&
        worker->type() == role && worker->activity() == "idle" &&
        !mappingp(worker->dutyAssignment()) &&
        !fixedEmplacementWorkerIsAssigned(holdings, location, rosterId);

    if (ret)
    {
        object domain = getService("domain");
        ret = provider["condition"] > 0 && objectp(domain) &&
            !domain->domainPendingProjectReferencesWorker(holdings,
                rosterId);
        mapping assignments = provider["assigned workers"];
        mixed roleWorkers = assignments[role];
        int assignedCount = pointerp(roleWorkers) ?
            sizeof(roleWorkers) : 0;
        ret &&= assignedCount < provider["blueprint"]["crew"][role];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int assignHenchmanToFixedEmplacementForPlayer(
    object player, string location, string section, string blueprint,
    string rosterId)
{
    int ret = 0;
    string requiredResearch =
        "/lib/instances/research/domains/tasks/basicTasks.c";
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;
    mapping providers = getCommittedFixedEmplacementProvidersForPlayer(
        player, location);
    mapping provider = 0;
    if (mappingp(providers))
    {
        foreach (string providerKey, mapping candidate in providers)
        {
            if (candidate["provider"]["section"] == section &&
                candidate["provider"]["blueprint"] == blueprint)
            {
                provider = candidate;
            }
        }
    }
    string key = mappingp(provider) ? provider["provider key"] : 0;
    mapping assignments = mappingp(provider) ?
        provider["assigned workers"] : ([]);
    string role = objectp(worker) ? worker->type() : 0;
    string reference = mappingp(provider) ? provider["duty reference"] : 0;

    if (objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch) &&
        mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        mappingp(provider) && member(providers, key) &&
        provider["condition"] > 0 &&
        mappingp(provider["blueprint"]["crew"]) &&
        member(provider["blueprint"]["crew"], role))
    {
        mixed roleWorkers = assignments[role];
        if (pointerp(roleWorkers) && member(roleWorkers, rosterId) >= 0)
        {
            mapping duty = objectp(worker) ?
                worker->dutyAssignment() : 0;
            ret = mappingp(duty) &&
                duty["duty"] == "fixed emplacement crew" &&
                duty["reference"] == reference;
        }
        else if (fixedEmplacementCrewCanAcceptWorker(holdings, player,
            location, rosterId, worker, role, provider) &&
            worker->assignDuty("fixed emplacement crew", reference))
        {
            mapping crews = mappingp(
                holdings[location]["fixed emplacement crews"]) ?
                holdings[location]["fixed emplacement crews"] : ([]);
            if (!mappingp(holdings[location]["fixed emplacement crews"]))
            {
                holdings[location]["fixed emplacement crews"] = crews;
            }
            if (!member(crews, key))
            {
                crews[key] = ([
                    "provider": provider["provider"] + ([]),
                    "assigned workers": ([])
                ]);
            }
            if (!pointerp(crews[key]["assigned workers"][role]))
            {
                crews[key]["assigned workers"][role] = ({});
            }
            crews[key]["assigned workers"][role] += ({ rosterId });
            player->persistDomainFacilityStateForService();
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int removeRosterIdFromCrew(mapping crews, string providerKey,
    string role, string rosterId)
{
    int ret = 0;
    mapping record = mappingp(crews[providerKey]) ?
        crews[providerKey] : 0;
    mapping assignedWorkers = mappingp(record) &&
        mappingp(record["assigned workers"]) ?
        record["assigned workers"] : 0;
    mixed rosterIds = mappingp(assignedWorkers) ?
        assignedWorkers[role] : 0;

    if (pointerp(rosterIds) && member(rosterIds, rosterId) >= 0)
    {
        mixed *remaining = ({});
        foreach (string assignedId in rosterIds)
        {
            if (assignedId != rosterId)
            {
                remaining += ({ assignedId });
            }
        }
        assignedWorkers[role] = remaining;
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseHenchmanFromFixedEmplacementForPlayer(
    object player, string location, string rosterId, string reference)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping henchmen = objectp(player) ?
        player->getDomainHenchmenForService() : 0;
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        mappingp(holdings[location]["fixed emplacement crews"]) &&
        fixedEmplacementWorkerIsLocal(player, henchmen, location, rosterId,
            worker))
    {
        mapping crews = holdings[location]["fixed emplacement crews"];
        foreach (string providerKey, mapping record in crews)
        {
            mapping assigned = mappingp(record["assigned workers"]) ?
                record["assigned workers"] : ([]);
            foreach (string role, mixed rosterIds in assigned)
            {
                if (pointerp(rosterIds) &&
                    member(rosterIds, rosterId) >= 0 &&
                    fixedEmplacementDutyReference(providerKey) == reference &&
                    worker->releaseDuty("fixed emplacement crew", reference))
                {
                    removeRosterIdFromCrew(crews, providerKey, role,
                        rosterId);
                    player->persistDomainFacilityStateForService();
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int fixedEmplacementIsStaffed(object player,
    string location, mapping provider)
{
    int ret = mappingp(provider) &&
        mappingp(provider["blueprint"]) &&
        mappingp(provider["blueprint"]["crew"]);
    mapping henchmen = objectp(player) ?
        player->getDomainHenchmenForService() : 0;
    mapping seen = ([]);

    if (ret)
    {
        foreach (string role, int required
            in provider["blueprint"]["crew"])
        {
            mixed rosterIds = provider["assigned workers"][role];
            int assigned = 0;
            if (required < 1 || !pointerp(rosterIds))
            {
                ret = 0;
            }
            else
            {
                foreach (string rosterId in rosterIds)
                {
                    object worker = objectp(player) ?
                        player->getHenchmanById(rosterId) : 0;
                    mapping duty = objectp(worker) ?
                        worker->dutyAssignment() : 0;
                    if (objectp(worker) && !member(seen, rosterId) &&
                        fixedEmplacementWorkerIsLocal(player, henchmen,
                            location, rosterId, worker) &&
                        worker->type() == role &&
                        mappingp(duty) &&
                        duty["duty"] == "fixed emplacement crew" &&
                        duty["reference"] == provider["duty reference"])
                    {
                        seen[rosterId] = 1;
                        assigned++;
                    }
                }
                ret &&= assigned >= required;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasFortificationResearch(object player)
{
    string researchPath =
        "/lib/instances/research/domains/troops/combat/fortifications/"
        "emplacement-command.c";

    return objectp(player) && function_exists("isResearched", player) &&
        player->isResearched(researchPath);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getFixedEmplacementDefenseForPlayer(object player,
    string location, string segment)
{
    int ret = 0;
    int fortificationBonus = hasFortificationResearch(player);
    mapping providers =
        getCommittedFixedEmplacementProvidersForPlayer(player, location);

    if (stringp(segment))
    {
        foreach (string providerKey, mapping provider in providers)
        {
            if (provider["segment"] == segment &&
                fixedEmplacementIsStaffed(player, location, provider) &&
                intp(provider["blueprint"]["defend ground attack"]) &&
                provider["condition"] > 0)
            {
                ret += to_int(provider["blueprint"]
                    ["defend ground attack"] * provider["condition"] /
                    100.0);
                if (fortificationBonus)
                {
                    ret += 2;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int damageFixedEmplacementsAtSegment(object player,
    mapping holdings, string location, string segment, int damage)
{
    int ret = 0;
    mapping providers = getCommittedFixedEmplacementProvidersForPlayer(
        player, location);

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        stringp(segment) && intp(damage) && damage > 0 &&
        member(player->getPlayerHoldingLocations(), location) > -1)
    {
        foreach (string providerKey, mapping provider in providers)
        {
            if (provider["segment"] == segment &&
                provider["condition"] > 0)
            {
                string section = provider["provider"]["section"];
                string selectedSection = provider["selected section"];
                mapping project = holdings[location]["upgrades"][section];
                mapping selection =
                    project["selected sections"][selectedSection];
                selection["condition"] =
                    max(({ 0, provider["condition"] - damage }));
                ret++;
            }
        }
    }

    return ret;
}

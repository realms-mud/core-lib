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
    string location, string section, string blueprint)
{
    mapping ret = 0;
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
        if ((!member(project, "disabled") || !project["disabled"]) &&
            (!member(project, "active") || project["active"]))
        {
            string key = fixedEmplacementProviderKey(provider);
            ret = ([
                "provider": provider,
                "blueprint": typedBlueprint,
                "segment": segment,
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
                        blueprint) : 0;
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
        ret = objectp(domain) &&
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
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;
    mapping providers = getCommittedFixedEmplacementProvidersForPlayer(
        player, location);
    mapping provider = mappingp(providers) ?
        fixedEmplacementProvider(holdings, location, section, blueprint) : 0;
    string key = mappingp(provider) ? provider["provider key"] : 0;
    mapping assignments = mappingp(provider) ?
        provider["assigned workers"] : ([]);
    string role = objectp(worker) ? worker->type() : 0;
    string reference = mappingp(provider) ? provider["duty reference"] : 0;

    if (objectp(player) && mappingp(holdings) && member(holdings, location) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        mappingp(provider) && member(providers, key) &&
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
public nomask int getFixedEmplacementDefenseForPlayer(object player,
    string location, string segment)
{
    int ret = 0;
    mapping providers =
        getCommittedFixedEmplacementProvidersForPlayer(player, location);

    if (stringp(segment))
    {
        foreach (string providerKey, mapping provider in providers)
        {
            if (provider["segment"] == segment &&
                fixedEmplacementIsStaffed(player, location, provider) &&
                intp(provider["blueprint"]["defend ground attack"]))
            {
                ret += provider["blueprint"]["defend ground attack"];
            }
        }
    }
    return ret;
}

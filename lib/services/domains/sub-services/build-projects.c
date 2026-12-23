//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";
virtual inherit "/lib/services/domains/sub-services/project-workers.c";
virtual inherit "/lib/services/domains/sub-services/build-construction.c";

#define MAX_OFFLINE_DOMAIN_PROJECTS 32

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyConstructionValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyConstructionValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyConstructionValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreProjectWorkers(object player, string location,
    string element, mapping project)
{
    if (mappingp(project["assigned workers"]))
    {
        string reference = member(project, "assignment reference") ?
            project["assignment reference"] :
            sprintf("%s:%s:%d", location, element,
                project["construction started"]);

        foreach (string workerType, mapping workers
            in project["assigned workers"])
        {
            foreach (string rosterId, mapping selection in workers)
            {
                object worker = player->getHenchmanById(rosterId);
                if (objectp(worker) &&
                    !member(selection, "legacy unresolved"))
                {
                    worker->assignDuty("pending project", reference);
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int grantProjectUnitProviders(object domainService,
    mapping roster, string location, string element, int started,
    mapping sections)
{
    int ret = 1;
    foreach (string section, mapping selection in sections)
    {
        if (mappingp(selection) && stringp(selection["selection"]))
        {
            string blueprint = selection["selection"];
            mapping provider = ([
                "type": "domain section",
                "holding": location,
                "section": element,
                "blueprint": blueprint
            ]);
            string constructionId = sprintf("%s:%s:%d:%s", location,
                element, started, section);
            mapping report =
                domainService->getTroopProviderGrantReport(blueprint);
            if (mappingp(report) && !report["complete"])
            {
                ret &&= domainService->recordUnresolvedDomainUnitProvider(
                    roster, constructionId, provider);
            }
            else
            {
                ret &&= domainService->grantDomainUnitProvider(roster,
                    constructionId, provider);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *activeProjectBlueprints(mapping project)
{
    string *ret = ({});
    if (mappingp(project["selected sections"]))
    {
        foreach (string section, mapping selection
            in project["selected sections"])
        {
            if (mappingp(selection) && stringp(selection["selection"]))
            {
                ret += ({ selection["selection"] });
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping prepareProjectUnitRoster(mapping holding,
    string location, string element, int started,
    mapping project, int isReplacement)
{
    mapping ret = 0;
    object domainService = getService("domain");

    if (objectp(domainService) && mappingp(project))
    {
        mapping roster = mappingp(holding["unit roster"]) ?
            copyConstructionValue(holding["unit roster"]) :
            domainService->createDomainUnitRoster();
        int isValid = mappingp(roster);

        if (isValid && isReplacement)
        {
            domainService->updateDomainUnitProvider(roster, location,
                element, activeProjectBlueprints(project));
        }
        else if (isValid && mappingp(project["selected sections"]))
        {
            isValid = grantProjectUnitProviders(domainService, roster,
                location, element, started, project["selected sections"]);
        }
        if (isValid)
        {
            ret = roster;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int releaseCompletedProjectWorkers(object player,
    string location, string element, int started, mapping project,
    mapping domainData)
{
    int ret = 1;
    string reference = member(project, "assignment reference") ?
        project["assignment reference"] :
        sprintf("%s:%s:%d", location, element, started);

    if (mappingp(project["assigned workers"]))
    {
        foreach (string workerType, mapping workers
            in project["assigned workers"])
        {
            foreach (string rosterId, mapping selection in workers)
            {
                if (!member(selection, "legacy unresolved"))
                {
                    if (objectp(player))
                    {
                        object worker = player->getHenchmanById(rosterId);
                        if (objectp(worker))
                        {
                            worker->releaseDuty("pending project",
                                reference);
                        }
                    }
                    else
                    {
                        object dueWork = getService("dueWork");
                        if (objectp(dueWork))
                        {
                            int released = dueWork->releaseSavedWorkerDuty(
                                domainData, rosterId, "pending project",
                                reference);
                            if (!released)
                            {
                                ret = 0;
                            }
                        }
                        else
                        {
                            ret = 0;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int promoteProject(object player, mapping holdings,
    string location, string element, int started, mapping domainData,
    int now)
{
    int ret = 0;
    mapping holding = mappingp(holdings) ? holdings[location] : 0;
    mapping projects = mappingp(holding) ?
        holding["pending projects"] : 0;
    mapping project = mappingp(projects) ? projects[element] : 0;

    if (mappingp(project) && project["construction started"] == started &&
        project["construction completion"] <= now)
    {
        int replacing = mappingp(holding["upgrades"]) &&
            member(holding["upgrades"], element);
        mapping roster = prepareProjectUnitRoster(holding, location,
            element, started, project, replacing);
        if (!mappingp(roster))
        {
            raise_error(sprintf("Could not update troop providers for "
                "completed domain project '%s' at '%s'.\n", element,
                location));
        }
        if (!releaseCompletedProjectWorkers(player, location, element,
            started, project, domainData))
        {
            raise_error(sprintf("Could not release saved workers for "
                "completed domain project '%s' at '%s'.\n", element,
                location));
        }
        if (!mappingp(holding["upgrades"]))
        {
            holding["upgrades"] = ([]);
        }
        holding["upgrades"][element] = project;
        holding["unit roster"] = roster;
        m_delete(projects, element);
        holding["topology revision"] =
            to_int(holding["topology revision"]) + 1;
        ret = 1;

        if (objectp(player) &&
            function_exists("refreshDomainRegionForService", player))
        {
            player->refreshDomainRegionForService(location);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void persistCompletedProjects(object player,
    mapping holdings, int completed)
{
    if (completed)
    {
        object dueWork = getService("dueWork");
        if (objectp(dueWork))
        {
            dueWork->initializeDomainFacilityWorkOrders(holdings, time());
        }

        if (member(({ "/lib/realizations/player.c",
            "/lib/realizations/wizard.c" }), program_name(player)) > -1 &&
            function_exists("savePlayerDomains", player) &&
            function_exists("Name", player) &&
            function_exists("snapshotDomainDataForService", player))
        {
            player->savePlayerDomains(player->Name(),
                player->snapshotDomainDataForService());
        }
        for (int index = 0; index < completed; index++)
        {
            catch(player->notifyCustomEvent(
                "onDomainProjectCompleted"); nolog);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void completeDomainProject(object player, string location,
    string element, int started)
{
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping holding = mappingp(holdings) ? holdings[location] : 0;
    mapping projects = mappingp(holding) ?
        holding["pending projects"] : 0;
    mapping project = mappingp(projects) ? projects[element] : 0;

    if (mappingp(project) && project["construction started"] == started)
    {
        int remaining = project["construction completion"] - time();
        if (remaining > 0)
        {
            call_out("completeDomainProject", remaining, player, location,
                element, started);
        }
        else
        {
            persistCompletedProjects(player, holdings,
                promoteProject(player, holdings, location, element,
                    started, 0, time()));
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int cancelDomainProject(object player, string location,
    string element)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping holding = mappingp(holdings) ? holdings[location] : 0;
    mapping projects = mappingp(holding) ?
        holding["pending projects"] : 0;
    mapping project = mappingp(projects) ? projects[element] : 0;

    if (objectp(player) && stringp(location) && stringp(element) &&
        mappingp(project) &&
        intp(project["construction completion"]) &&
        project["construction completion"] > time() &&
        function_exists("persistPlayerState", player))
    {
        string reference = domainProjectAssignmentReference(location,
            element, project);
        m_delete(projects, element);
        if (mappingp(project["assigned workers"]))
        {
            foreach (string workerType, mapping workers
                in project["assigned workers"])
            {
                foreach (string rosterId, mapping selection in workers)
                {
                    object worker = player->getHenchmanById(rosterId);
                    if (objectp(worker))
                    {
                        worker->releaseDuty("pending project", reference);
                    }
                }
            }
        }

        mixed saveFailure = catch(ret =
            player->persistPlayerState(({})); nolog);
        if (!ret)
        {
            projects[element] = project;
            restoreProjectWorkers(player, location, element, project);
            if (saveFailure &&
                (!function_exists("domainProjectStartNeedsReconnect",
                    player) || !player->domainProjectStartNeedsReconnect()))
            {
                raise_error(sprintf("Could not persist domain project "
                    "cancellation: %O\n", saveFailure));
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void scheduleDomainProjectCompletion(object player,
    string location, string element, int started)
{
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping holding = mappingp(holdings) ? holdings[location] : 0;
    mapping projects = mappingp(holding) ?
        holding["pending projects"] : 0;
    mapping project = mappingp(projects) ? projects[element] : 0;

    if (mappingp(project) && project["construction started"] == started)
    {
        call_out("completeDomainProject",
            max(({ 0, project["construction completion"] - time() })),
            player, location, element, started);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int reconcileDueProjects(object player, mapping holdings,
    int processed)
{
    int completed = 0;
    foreach (string location, mapping holding in holdings)
    {
        mapping projects = holding["pending projects"];
        if (processed < 32 && mappingp(projects))
        {
            foreach (string element, mapping project in projects)
            {
                if (processed < 32 && mappingp(project) &&
                    member(project, "construction started") &&
                    member(project, "construction completion") &&
                    project["construction completion"] <= time())
                {
                    processed++;
                    completed += promoteProject(player, holdings, location,
                        element, project["construction started"], 0,
                        time());
                }
            }
        }
    }
    if (processed == 32)
    {
        call_out("reconcilePendingDomainProjects", 1, player);
    }
    persistCompletedProjects(player, holdings, completed);
    return completed;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restorePendingProjectWorkers(object player,
    mapping holdings)
{
    foreach (string location, mapping holding in holdings)
    {
        mapping projects = holding["pending projects"];
        if (mappingp(projects))
        {
            foreach (string element, mapping project in projects)
            {
                if (mappingp(project) &&
                    member(project, "construction started") &&
                    member(project, "construction completion"))
                {
                    restoreProjectWorkers(player, location, element,
                        project);
                    if (project["construction completion"] > time())
                    {
                        scheduleDomainProjectCompletion(player, location,
                            element, project["construction started"]);
                    }
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask int reconcilePendingDomainProjects(object player)
{
    int completed = 0;
    int processed = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;

    if (mappingp(holdings))
    {
        restorePendingProjectWorkers(player, holdings);
        completed = reconcileDueProjects(player, holdings, processed);
    }
    return completed;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping processOfflineDomainProjects(mapping domainData,
    int now)
{
    mapping ret = ([ "success": 1, "changed": 0, "processed": 0,
        "error": "" ]);
    mapping holdings = mappingp(domainData) ?
        domainData["holdings"] : 0;

    if (mappingp(holdings) && intp(now) && now > 0)
    {
        string *locations = sort_array(m_indices(holdings),
            (: $1 > $2 :));
        int failed = 0;

        foreach (string location in locations)
        {
            mapping holding = holdings[location];
            mapping projects = mappingp(holding) ?
                holding["pending projects"] : 0;
            string *elements = mappingp(projects) ?
                sort_array(m_indices(projects), (: $1 > $2 :)) : ({});

            foreach (string element in elements)
            {
                mapping project = projects[element];
                if (!failed &&
                    ret["processed"] < MAX_OFFLINE_DOMAIN_PROJECTS &&
                    mappingp(project) &&
                    intp(project["construction started"]) &&
                    intp(project["construction completion"]) &&
                    project["construction completion"] <= now)
                {
                    mixed errors = catch(
                        ret["changed"] = promoteProject(0, holdings,
                            location, element,
                            project["construction started"], domainData,
                            now); nolog);

                    if (errors || !ret["changed"])
                    {
                        failed = 1;
                        ret["success"] = 0;
                        ret["error"] = sprintf(
                            "Could not safely complete domain project "
                            "'%s' at '%s'.", element, location);
                    }
                    else
                    {
                        ret["processed"]++;
                    }
                }
            }
        }

        if (ret["changed"])
        {
            object dueWork = getService("dueWork");
            if (objectp(dueWork))
            {
                dueWork->initializeDomainFacilityWorkOrders(holdings, now);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int canStartDomainUpgrade(object player, mapping holding,
    mapping holdings, string element, mapping componentData)
{
    int campaignActive = mappingp(holding) &&
        (stringp(holding["active domain campaign"]) ||
            stringp(holding["defending domain campaign"]) ||
            stringp(holding["active npc enclave campaign"]));
    int projectActive = mappingp(holding) &&
        mappingp(holding["pending projects"]) &&
        member(holding["pending projects"], element);

    return objectp(player) && mappingp(componentData) &&
        mappingp(holding) && !campaignActive && !projectActive &&
        domainProjectWorkersAreAvailable(player, componentData, holdings);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int commitStartedDomainUpgrade(object player,
    mapping holding, string location, string element, mapping builtElement)
{
    int ret = 0;
    builtElement["assignment reference"] =
        domainProjectAssignmentReference(location, element, builtElement);

    if (reserveDomainProjectWorkers(player, location, element, builtElement))
    {
        mapping materialConsumption =
            mappingp(builtElement["required materials"]) &&
            consumeConstructionMaterials(player, location,
                builtElement["required materials"]);

        if (mappingp(materialConsumption))
        {
            if (!mappingp(holding["pending projects"]))
            {
                holding["pending projects"] = ([]);
            }
            holding["pending projects"][element] = builtElement;

            mixed saveFailure = catch(ret = player->persistPlayerState(
                materialConsumption["removed items"]); nolog);
            if (ret)
            {
                destroyConsumedConstructionMaterials(materialConsumption);
                scheduleDomainProjectCompletion(player, location, element,
                    builtElement["construction started"]);
            }
            else
            {
                m_delete(holding["pending projects"], element);
                if (!restoreConstructionMaterials(player,
                    materialConsumption))
                {
                    raise_error("Could not restore consumed construction "
                        "materials.\n");
                }
                releaseDomainProjectWorkers(player, location, element,
                    builtElement);
                if (saveFailure)
                {
                    if (!player->domainProjectStartNeedsReconnect())
                    {
                        raise_error(sprintf("Could not persist domain "
                            "project start: %O\n", saveFailure));
                    }
                }
            }
        }
        else
        {
            releaseDomainProjectWorkers(player, location, element,
                builtElement);
        }
    }
    else if (mappingp(builtElement["assigned workers"]))
    {
        releaseDomainProjectWorkers(player, location, element, builtElement);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int startDomainUpgrade(object player, mapping holdings,
    string location, string element, string upgrade, mapping componentData)
{
    int ret = 0;
    mapping holding = mappingp(holdings) ? holdings[location] : 0;

    if (canStartDomainUpgrade(player, holding, holdings, element,
        componentData))
    {
        mapping builtElement = build(player, location, holding["type"],
            element, upgrade, componentData);

        if (mappingp(builtElement) &&
            member(builtElement, "construction started") &&
            member(builtElement, "construction duration") &&
            member(builtElement, "construction completion"))
        {
            ret = commitStartedDomainUpgrade(player, holding, location,
                element, builtElement);
        }
    }
    return ret;
}

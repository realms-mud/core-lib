//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int validWorkerSelection(string workerType,
    mapping selection)
{
    int ret = 0;
    if (mappingp(selection) &&
        member(selection, "temporary hire data"))
    {
        mapping workerData = selection["temporary hire data"];
        ret = mappingp(workerData) &&
            workerData["type"] == workerType &&
            workerData["activity"] == "idle";
    }
    else
    {
        object worker = mappingp(selection) ? selection["object"] : 0;
        ret = objectp(worker) && function_exists("activity", worker) &&
            worker->activity() == "idle";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validWorkerTypeSelections(string workerType,
    int required, mapping selections)
{
    int ret = mappingp(selections) && sizeof(selections) >= required;
    if (mappingp(selections))
    {
        foreach (string workerName, mapping selection in selections)
        {
            ret &&= validWorkerSelection(workerType, selection);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int validWorkers(mapping construction,
    mapping componentData)
{
    int ret = !member(construction, "workers") ||
        mappingp(construction["workers"]);

    if (ret && member(construction, "workers") &&
        sizeof(construction["workers"]))
    {
        mapping assigned = componentData["assigned workers"];
        ret = member(componentData, "assigned workers") &&
            mappingp(assigned);
        if (ret)
        {
            foreach (string workerType, int required
                in construction["workers"])
            {
                ret &&= validWorkerTypeSelections(workerType, required,
                    assigned[workerType]);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int domainPendingProjectReferencesWorker(mapping holdings,
    string rosterId)
{
    int ret = 0;

    foreach (string location, mapping holding in holdings)
    {
        if (mappingp(holding["pending projects"]))
        {
            foreach (string element, mapping project
                in holding["pending projects"])
            {
                if (mappingp(project) &&
                    mappingp(project["assigned workers"]))
                {
                    foreach (string workerType, mapping workers
                        in project["assigned workers"])
                    {
                        if (member(workers, rosterId) &&
                            mappingp(workers[rosterId]) &&
                            !member(workers[rosterId], "legacy unresolved"))
                        {
                            ret = 1;
                        }
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string projectWorkerRosterId(mapping selection)
{
    string ret = 0;
    object worker = mappingp(selection) ? selection["object"] : 0;

    if (mappingp(selection) && stringp(selection["worker id"]))
    {
        ret = selection["worker id"];
    }
    else if (objectp(worker) && function_exists("rosterId", worker))
    {
        ret = worker->rosterId();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int projectWorkerIsAvailable(object player,
    mapping holdings, string rosterId, mapping assignedIds)
{
    object worker = player->getHenchmanById(rosterId);
    mapping assignment = objectp(worker) ? worker->dutyAssignment() : 0;

    int ret = !member(assignedIds, rosterId) && objectp(worker) &&
        worker->activity() == "idle" && !mappingp(assignment) &&
        !domainPendingProjectReferencesWorker(holdings, rosterId);

    assignedIds[rosterId] = 1;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int domainProjectWorkersAreAvailable(object player,
    mapping componentData, mapping holdings)
{
    int ret = objectp(player) && mappingp(componentData) &&
        mappingp(holdings);
    mapping assignedIds = ([]);

    if (ret && mappingp(componentData["assigned workers"]))
    {
        foreach (string workerType, mapping workers
            in componentData["assigned workers"])
        {
            foreach (string selectionKey, mapping selection in workers)
            {
                string rosterId = projectWorkerRosterId(selection);
                if (stringp(rosterId) && sizeof(rosterId))
                {
                    ret &&= projectWorkerIsAvailable(player, holdings,
                        rosterId, assignedIds);
                }
                else
                {
                    ret &&= mappingp(selection) &&
                        member(selection, "temporary hire data");
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask string domainProjectAssignmentReference(string location,
    string element, mapping project)
{
    return member(project, "assignment reference") ?
        project["assignment reference"] :
        sprintf("%s:%s:%d", location, element,
            project["construction started"]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int reserveDomainProjectWorkers(object player,
    string location, string element, mapping project)
{
    int ret = objectp(player) && mappingp(project);
    string reference = domainProjectAssignmentReference(location, element,
        project);
    string *reserved = ({});

    if (ret && mappingp(project["assigned workers"]))
    {
        foreach (string workerType, mapping workers
            in project["assigned workers"])
        {
            foreach (string rosterId, mapping selection in workers)
            {
                object worker = player->getHenchmanById(rosterId);
                if (ret && objectp(worker))
                {
                    ret = worker->assignDuty("pending project", reference);
                    if (ret)
                    {
                        reserved += ({ rosterId });
                    }
                }
                else
                {
                    ret = 0;
                }
            }
        }
    }

    if (!ret)
    {
        foreach (string rosterId in reserved)
        {
            object worker = player->getHenchmanById(rosterId);
            if (objectp(worker))
            {
                worker->releaseDuty("pending project", reference);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void releaseDomainProjectWorkers(object player,
    string location, string element, mapping project)
{
    string reference = domainProjectAssignmentReference(location, element,
        project);

    if (objectp(player) && mappingp(project["assigned workers"]))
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
                    if (mappingp(selection) &&
                        member(selection, "temporary hire data"))
                    {
                        getService("domain")->removeHenchmanForPlayer(
                            player, location, rosterId);
                        if (objectp(worker))
                        {
                            destruct(worker);
                        }
                    }
                }
            }
        }
    }
}

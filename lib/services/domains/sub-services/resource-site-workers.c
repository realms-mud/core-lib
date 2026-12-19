//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/domains/sub-services/core.c";

public nomask int domainPendingProjectReferencesWorker(mapping holdings,
    string rosterId);

/////////////////////////////////////////////////////////////////////////////
private nomask string facilityWorkOrderReference(string location)
{
    return sprintf("domain facility:%s:mining company", location);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int miningCompanyIsOperational(mapping holdings,
    string location)
{
    int ret = 0;
    mapping holding = mappingp(holdings) && member(holdings, location) ?
        holdings[location] : 0;
    mapping upgrades = mappingp(holding) &&
        mappingp(holding["upgrades"]) ? holding["upgrades"] : ([]);

    foreach (string element, mapping upgrade in upgrades)
    {
        if (mappingp(upgrade) && upgrade["name"] == "mining company")
        {
            ret = !member(upgrade, "condition") ||
                (intp(upgrade["condition"]) &&
                    upgrade["condition"] > 0 &&
                    upgrade["condition"] <= 100);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int facilityWorkerIsAssignable(mapping holdings,
    mapping henchmen, string location, string rosterId, mapping workOrder,
    object worker, string role, string reference)
{
    int ret = mappingp(workOrder) &&
        member(({ "miner", "foreman" }), role) >= 0 &&
        miningCompanyIsOperational(holdings, location) &&
        workOrder["source remaining"] > 0 &&
        workOrder["stock"] < workOrder["capacity"] &&
        member(henchmen, location) &&
        member(henchmen[location], rosterId) &&
        henchmen[location][rosterId] == worker &&
        mappingp(workOrder["assigned workers"]);

    if (ret)
    {
        string assignedId = workOrder["assigned workers"][role];
        mapping duty = worker->dutyAssignment();
        ret = (assignedId == rosterId && mappingp(duty) &&
            duty["duty"] == "facility work order" &&
            duty["reference"] == reference) ||
            (!stringp(assignedId) && worker->activity() == "idle" &&
            !mappingp(duty) &&
            !getService("domain")->domainPendingProjectReferencesWorker(
                holdings, rosterId));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int registerFacilityWorker(object player, mapping workOrder,
    string rosterId, object worker, string role, string reference)
{
    int ret = 0;
    string assignedId = workOrder["assigned workers"][role];
    mapping duty = worker->dutyAssignment();

    if (assignedId == rosterId && mappingp(duty) &&
        duty["duty"] == "facility work order" &&
        duty["reference"] == reference)
    {
        ret = 1;
    }
    else if (!stringp(assignedId) &&
        worker->activity() == "idle" && !mappingp(duty))
    {
        int alreadyAssigned = 0;
        foreach (string assignedRole, string otherId
            in workOrder["assigned workers"])
        {
            alreadyAssigned ||= otherId == rosterId;
        }
        if (!alreadyAssigned &&
            worker->assignDuty("facility work order", reference))
        {
            workOrder["assigned workers"][role] = rosterId;
            workOrder["last processed"] = time();
            player->persistDomainFacilityStateForService();
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int assignHenchmanToFacilityWorkOrderForPlayer(object player,
    string location, string rosterId)
{
    int ret = 0;
    string requiredResearch =
        "/lib/instances/research/domains/tasks/basicTasks.c";
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping henchmen = objectp(player) ?
        player->getDomainHenchmenForService() : 0;

    if (objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        stringp(rosterId) && sizeof(rosterId))
    {
        getService("dueWork")->initializeDomainFacilityWorkOrders(holdings,
            time());
        mapping workOrders = holdings[location]["facility work orders"];
        mapping workOrder = mappingp(workOrders) ?
            workOrders["mining company"] : 0;
        object worker = player->getHenchmanById(rosterId);
        string role = objectp(worker) ? worker->type() : 0;
        string reference = facilityWorkOrderReference(location);

        if (mappingp(workOrder) &&
            facilityWorkerIsAssignable(holdings, henchmen, location,
                rosterId, workOrder, worker, role, reference))
        {
            ret = registerFacilityWorker(player, workOrder, rosterId,
                worker, role, reference);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseHenchmanFromFacilityWorkOrderForPlayer(
    object player, string location, string rosterId)
{
    int ret = 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    mapping henchmen = objectp(player) ?
        player->getDomainHenchmenForService() : 0;

    if (objectp(player) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        stringp(rosterId) && sizeof(rosterId) &&
        mappingp(holdings[location]["facility work orders"]) &&
        mappingp(holdings[location]["facility work orders"]
            ["mining company"]))
    {
        mapping workOrder = holdings[location]["facility work orders"]
            ["mining company"];
        object worker = player->getHenchmanById(rosterId);
        string role = objectp(worker) ? worker->type() : 0;

        if (member(({ "miner", "foreman" }), role) >= 0 &&
            mappingp(workOrder["assigned workers"]) &&
            workOrder["assigned workers"][role] == rosterId &&
            member(henchmen, location) &&
            member(henchmen[location], rosterId) &&
            henchmen[location][rosterId] == worker &&
            worker->releaseDuty("facility work order",
                facilityWorkOrderReference(location)))
        {
            workOrder["assigned workers"][role] = 0;
            workOrder["last processed"] = time();
            player->persistDomainFacilityStateForService();
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setMiningCompanyProductionPausedForPlayer(object player,
    string location, int paused)
{
    int ret = 0;
    mapping holdings = objectp(player) &&
        function_exists("getDomainHoldingsForService", player) ?
        player->getDomainHoldingsForService() : 0;

    if (objectp(player) &&
        member(player->getPlayerHoldingLocations(), location) > -1 &&
        mappingp(holdings) && member(holdings, location) &&
        mappingp(holdings[location]["facility work orders"]) &&
        mappingp(holdings[location]["facility work orders"]
            ["mining company"]) &&
        (paused == 0 || paused == 1) &&
        function_exists("persistDomainStockStateForService", player))
    {
        mapping workOrder = holdings[location]["facility work orders"]
            ["mining company"];
        int isPaused = workOrder["paused"] == 1;

        if (isPaused != paused && intp(workOrder["last processed"]))
        {
            int previousLastProcessed = workOrder["last processed"];
            int hadPaused = member(workOrder, "paused");
            mixed previousPaused = workOrder["paused"];

            workOrder["paused"] = paused;
            workOrder["last processed"] = time();
            if (player->persistDomainStockStateForService())
            {
                ret = 1;
            }
            else
            {
                workOrder["last processed"] = previousLastProcessed;
                if (hadPaused)
                {
                    workOrder["paused"] = previousPaused;
                }
                else
                {
                    m_delete(workOrder, "paused");
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int assignHenchmanToDutyForPlayer(object player,
    string rosterId, string duty, string reference)
{
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;
    mapping holdings = objectp(player) ?
        player->getDomainHoldingsForService() : 0;
    string requiredResearch =
        "/lib/instances/research/domains/tasks/basicTasks.c";
    int hasResearch = objectp(player) &&
        function_exists("canApplyResearchBonus", player) &&
        player->canApplyResearchBonus(requiredResearch);
    int ret = hasResearch && objectp(worker) &&
        duty != "facility work order" &&
        !domainPendingProjectReferencesWorker(holdings, rosterId);

    if (ret)
    {
        ret = worker->assignDuty(duty, reference);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int releaseHenchmanDutyForPlayer(object player,
    string rosterId, string duty, string reference)
{
    object worker = objectp(player) ?
        player->getHenchmanById(rosterId) : 0;
    int ret = objectp(worker) && duty != "facility work order";

    if (ret)
    {
        ret = worker->releaseDuty(duty, reference);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int removeWorkerFromFacilityWorkOrders(mapping holdings,
    string rosterId)
{
    int ret = 0;
    foreach (string location, mapping holding in holdings)
    {
        mapping workOrders = holding["facility work orders"];
        mapping workOrder = mappingp(workOrders) ?
            workOrders["mining company"] : 0;
        if (mappingp(workOrder) &&
            mappingp(workOrder["assigned workers"]))
        {
            foreach (string role, mixed assignedId
                in workOrder["assigned workers"])
            {
                if (assignedId == rosterId)
                {
                    workOrder["assigned workers"][role] = 0;
                    workOrder["last processed"] = time();
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int removeWorkerFromResourceSiteWorkOrders(
    mapping holdings, string rosterId)
{
    int ret = 0;
    foreach (string location, mapping holding in holdings)
    {
        mapping workOrders = holding["resource site work orders"];
        if (mappingp(workOrders))
        {
            foreach (string siteIdentity, mapping workOrder
                in workOrders)
            {
                if (mappingp(workOrder))
                {
                    mapping assignedWorkers =
                        workOrder["assigned workers"];
                    int removed = 0;
                    if (mappingp(assignedWorkers))
                    {
                        foreach (string role, mixed assignedId
                            in assignedWorkers)
                        {
                            if (assignedId == rosterId)
                            {
                                assignedWorkers[role] = 0;
                                removed = 1;
                            }
                        }
                    }
                    if (removed)
                    {
                        workOrder["last processed"] = time();
                        if (pointerp(workOrder["seasons"]) &&
                            sizeof(workOrder["seasons"]))
                        {
                            object environmentService =
                                getService("environment");
                            if (!objectp(environmentService) ||
                                !function_exists("worldMinute",
                                    environmentService))
                            {
                                raise_error("Could not reset seasonal "
                                    "resource site clock after worker "
                                    "removal.\n");
                            }
                            workOrder["last processed world minute"] =
                                environmentService->worldMinute();
                            workOrder["seasonal cycle progress"] = 0;
                        }
                        ret = 1;
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int removeWorkerFromFixedEmplacementCrews(
    mapping holdings, string rosterId)
{
    int ret = 0;
    foreach (string location, mapping holding in holdings)
    {
        mapping crews = mappingp(holding["fixed emplacement crews"]) ?
            holding["fixed emplacement crews"] : ([]);
        foreach (string providerKey, mapping record in crews)
        {
            mapping assigned = mappingp(record["assigned workers"]) ?
                record["assigned workers"] : ([]);
            foreach (string role, mixed rosterIds in assigned)
            {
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
                    assigned[role] = remaining;
                    ret = 1;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void removeWorkerFromPendingProjects(mapping holdings,
    string rosterId)
{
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
                            !member(workers[rosterId],
                                "legacy unresolved"))
                        {
                            m_delete(workers, rosterId);
                        }
                    }
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void removeWorkerVehicleAssignments(object player,
    string rosterId)
{
    if (function_exists("getVehicles", player))
    {
        foreach (object vehicle in player->getVehicles())
        {
            if (objectp(vehicle) && function_exists("getCrew", vehicle))
            {
                mapping crew = vehicle->getCrew();
                foreach (string slot, mixed assignedId in crew)
                {
                    if (assignedId == rosterId)
                    {
                        vehicle->unassignHenchman(slot);
                    }
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask string resolvePlayerHenchmanRosterId(mapping henchmen,
    string location, string key)
{
    string ret = 0;
    if (member(henchmen, location) && stringp(key))
    {
        ret = member(henchmen[location], key) ? key : 0;
        if (!stringp(ret))
        {
            int matches = 0;
            foreach (string candidateId, object worker
                in henchmen[location])
            {
                if (objectp(worker) && worker->short() == key)
                {
                    ret = candidateId;
                    matches++;
                }
            }
            if (matches != 1)
            {
                ret = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int removeHenchmanForPlayer(object player, string location,
    string key)
{
    int ret = 0;
    mapping holdings = ([]);
    mapping henchmen = ([]);
    if (objectp(player))
    {
        holdings = player->getDomainHoldingsForService();
        henchmen = player->getDomainHenchmenForService();
    }
    string rosterId = resolvePlayerHenchmanRosterId(henchmen, location, key);
    object worker = stringp(rosterId) ? henchmen[location][rosterId] : 0;

    if (objectp(worker) &&
        getService("domain")->returnResourceSiteToolsForWorker(player,
            rosterId, worker))
    {
        getService("domain")->removeHenchmanCommanderAssignmentsForPlayer(
            player, rosterId, worker);
        worker->detachFromLeader();
        m_delete(henchmen[location], rosterId);
        removeWorkerFromFacilityWorkOrders(holdings, rosterId);
        removeWorkerFromResourceSiteWorkOrders(holdings, rosterId);
        removeWorkerFromFixedEmplacementCrews(holdings, rosterId);
        removeWorkerVehicleAssignments(player, rosterId);
        removeWorkerFromPendingProjects(holdings, rosterId);
        ret = 1;
    }
    return ret;
}

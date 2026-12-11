//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

#define MAX_HULL_WORK_PER_OWNER 16

/////////////////////////////////////////////////////////////////////////////
private nomask int releaseSavedHullWorker(mapping workers, string workerId,
    string reference)
{
    int ret = 0;
    mapping record = workers[workerId];
    object worker = clone_object("/lib/realizations/henchman.c");
    mixed errors = 0;

    if (mappingp(record) && record["record version"] == 1 &&
        stringp(record["follower data"]))
    {
        errors = catch(worker->restoreFollowerData(
            record["follower data"]); nolog);
    }
    else
    {
        errors = "Invalid saved worker record.";
    }

    if (!errors)
    {
        int released = 0;
        errors = catch(released = worker->releaseDuty(
            "hull construction", reference); nolog);
        if (!errors && released)
        {
            record["follower data"] = worker->getFollowerData();
            workers[workerId] = record;
            ret = 1;
        }
    }
    if (objectp(worker))
    {
        destruct(worker);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int releaseHullWorkerFromDomain(mapping domainData,
    string workerId, string reference)
{
    int ret = 0;
    mapping henchmen = domainData["henchmen"];

    foreach (string location in m_indices(henchmen))
    {
        mapping workers = henchmen[location];
        if (!ret && mappingp(workers) && member(workers, workerId))
        {
            ret = releaseSavedHullWorker(workers, workerId, reference);
            henchmen[location] = workers;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int releaseOfflineHullWorkers(mapping domainData,
    mapping project)
{
    int ret = mappingp(domainData["henchmen"]) &&
        mappingp(project["assigned workers"]) &&
        stringp(project["assignment reference"]) &&
        sizeof(project["assignment reference"]);
    mapping foundWorkers = ([]);
    string reference = project["assignment reference"];

    if (ret)
    {
        foreach (string role, string *workerIds
            in project["assigned workers"])
        {
            foreach (string workerId in workerIds)
            {
                if (!stringp(workerId) || !sizeof(workerId) ||
                    member(foundWorkers, workerId))
                {
                    ret = 0;
                }
                else
                {
                    foundWorkers[workerId] = 1;
                    if (!releaseHullWorkerFromDomain(domainData, workerId,
                        reference))
                    {
                        ret = 0;
                    }
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed configureOfflineHullVehicle(object vehicle,
    mapping project, string blueprintId, string requestId)
{
    mixed errors = catch(vehicle->set("vehicle type", blueprintId); nolog);

    if (!errors)
    {
        errors = catch(vehicle->setLocation(project["location"]); nolog);
    }
    if (!errors)
    {
        errors = catch(vehicle->set("hull construction request", requestId);
            nolog);
    }

    object vehicleService = getService("vehicle");
    mapping blueprint = vehicleService->queryVehicleBlueprint(blueprintId);
    if (!errors && mappingp(blueprint) && sizeof(blueprint))
    {
        errors = catch(vehicle->initializeVehicle(blueprint); nolog);
    }
    else if (!errors)
    {
        errors = "Hull blueprint is no longer available.";
    }

    if (!errors)
    {
        errors = catch(vehicle->set("name",
            sprintf("%s hull %s", capitalize(blueprintId), requestId)); nolog);
    }
    return errors;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping offlineHullVehicleRecord(object vehicle,
    string vehicleId)
{
    mapping ret = 0;
    string itemData = vehicle->query("all");
    int currentStructure = vehicle->getCurrentStructure();

    if (stringp(itemData) && sizeof(itemData) && currentStructure >= 0)
    {
        ret = ([
            "id": vehicleId,
            "item data": itemData,
            "current structure": currentStructure
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping createOfflineHullRecord(mapping project,
    mixed *vehicles)
{
    mapping ret = ([ "success": 0, "record": ([]) ]);
    string blueprintId = project["blueprint"];
    string requestId = project["request id"];
    string vehicleId = "hull-" + requestId;
    int duplicate = 0;

    foreach (mapping vehicleRecord in vehicles)
    {
        if (mappingp(vehicleRecord) && vehicleRecord["id"] == vehicleId)
        {
            duplicate = 1;
        }
    }

    if (!duplicate && stringp(blueprintId) && sizeof(blueprintId) &&
        stringp(requestId) && sizeof(requestId) &&
        stringp(project["location"]) && sizeof(project["location"]))
    {
        object vehicle = clone_object("/lib/items/vehicle.c");
        mixed errors = configureOfflineHullVehicle(vehicle, project,
            blueprintId, requestId);
        mapping record = !errors ?
            offlineHullVehicleRecord(vehicle, vehicleId) : 0;

        if (mappingp(record))
        {
            ret = ([ "success": 1, "record": record ]);
        }
        if (objectp(vehicle))
        {
            destruct(vehicle);
        }
    }
    return ret;
}

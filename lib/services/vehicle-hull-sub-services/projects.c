//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/vehicle-hull-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int hullMaterialRequirementsMatch(
    mapping blueprintRequirements, mapping requestedRequirements)
{
    int ret = mappingp(blueprintRequirements) &&
        mappingp(requestedRequirements) &&
        sizeof(blueprintRequirements) == sizeof(requestedRequirements);
    foreach (string materialClass, int quantity in blueprintRequirements)
    {
        ret &&= member(requestedRequirements, materialClass) &&
            intp(requestedRequirements[materialClass]) &&
            requestedRequirements[materialClass] == quantity;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping hullMaterialPlan(object user, string location,
    mapping requirements)
{
    mapping ret = ([]);
    mapping warehouse = objectp(user) &&
        function_exists("getWarehouse", user) ?
        user->getWarehouse(location) : ([]);
    mapping stock = mappingp(warehouse["inventory"]) ?
        warehouse["inventory"] : ([]);
    mapping remaining = mappingp(requirements) ?
        requirements + ([]) : ([]);
    string *items = sort_array(m_indices(stock), (: $1 > $2 :));
    int satisfied = sizeof(remaining) > 0;

    foreach (string itemBlueprint in items)
    {
        string materialClass = hullMaterialClass(itemBlueprint);
        int isMaterial = isRegisteredHullMaterial(user, itemBlueprint);
        if (isMaterial && member(remaining, materialClass) &&
            intp(stock[itemBlueprint]) && stock[itemBlueprint] > 0 &&
            intp(remaining[materialClass]) &&
            remaining[materialClass] > 0)
        {
            int used = (stock[itemBlueprint] < remaining[materialClass]) ?
                stock[itemBlueprint] : remaining[materialClass];
            ret[itemBlueprint] = used;
            remaining[materialClass] -= used;
        }
    }
    foreach (string materialClass, int quantity in remaining)
    {
        satisfied &&= quantity <= 0;
    }
    if (!satisfied)
    {
        ret = ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask object findHullVehicleForRequest(object user,
    string requestId)
{
    object ret = 0;
    object *fleet = objectp(user) &&
        function_exists("getVehicles", user) ? user->getVehicles() : ({});
    foreach (object vehicle in fleet)
    {
        if (!objectp(ret) && objectp(vehicle) &&
            vehicle->query("hull construction request") == requestId)
        {
            ret = vehicle;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void releaseHullProjectWorkers(object user, mapping project)
{
    if (mappingp(project["assigned workers"]))
    {
        string reference = project["assignment reference"];
        foreach (string role, string *workerIds
            in project["assigned workers"])
        {
            foreach (string workerId in workerIds)
            {
                getService("domain")->releaseHenchmanDutyForPlayer(user,
                    workerId, "hull construction", reference);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistHullOwner(object user)
{
    return objectp(user) &&
        function_exists("persistTraderStateForService", user) &&
        user->persistTraderStateForService();
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validHullProjectRequest(object user, string requestId,
    string blueprintId, string yardType, string location, int duration,
    mapping materialRequirements, mapping assignedWorkers)
{
    return objectp(user) && stringp(requestId) && sizeof(requestId) &&
        stringp(location) && sizeof(location) && intp(duration) &&
        user->getCurrentLocation() == location && duration > 0 &&
        mappingp(materialRequirements) && mappingp(assignedWorkers);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping hullProjectContext(object user, string blueprintId,
    string yardType, string location, int duration,
    mapping materialRequirements, mapping assignedWorkers)
{
    object vehicleService = getService("vehicle");
    mapping blueprint = vehicleService->queryVehicleBlueprint(blueprintId);
    mapping construction = mappingp(blueprint) ?
        blueprint["hull construction"] : ([]);
    mapping workerRequirements =
        mappingp(construction) && mappingp(construction["workers"]) ?
        construction["workers"] : ([]);
    mapping prerequisites = mappingp(blueprint) &&
        mappingp(blueprint["prerequisites"]) ?
        blueprint["prerequisites"] : ([]);
    mapping plan = hullMaterialPlan(user, location, materialRequirements);
    int valid = mappingp(construction) &&
        construction["yard type"] == yardType &&
        hullConstructionDuration(user, blueprint, construction) ==
            duration &&
        sizeof(workerRequirements) > 0 &&
        !sizeof(validateHullPrerequisites(user, prerequisites)) &&
        hullMaterialRequirementsMatch(blueprint["crafting materials"],
            materialRequirements) &&
        !sizeof(validateHullWorkers(user, location, workerRequirements,
            assignedWorkers)) && sizeof(plan) > 0;
    return ([
        "valid": valid,
        "worker requirements": workerRequirements,
        "plan": plan
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping reserveHullProjectWorkers(object user,
    mapping assignedWorkers, string reference)
{
    mapping ret = ([ "valid": 1, "worker ids": ([]), "reserved": ({}) ]);
    foreach (string role, mapping workers in assignedWorkers)
    {
        ret["worker ids"][role] = m_indices(workers);
        foreach (string workerId in m_indices(workers))
        {
            if (getService("domain")->assignHenchmanToDutyForPlayer(user,
                workerId, "hull construction", reference))
            {
                ret["reserved"] += ({ workerId });
            }
            else
            {
                ret["valid"] = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void releaseReservedHullWorkers(object user,
    string *reserved, string reference)
{
    foreach (string workerId in reserved)
    {
        getService("domain")->releaseHenchmanDutyForPlayer(user, workerId,
            "hull construction", reference);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping hullProjectData(string requestId, string blueprintId,
    string yardType, string location, int duration, int started,
    mapping plan, mapping workerIds, string reference)
{
    return ([
        "request id": requestId,
        "blueprint": blueprintId,
        "yard type": yardType,
        "location": location,
        "status": "in progress",
        "construction started": started,
        "construction completion": started + duration,
        "duration": duration,
        "materials consumed": plan,
        "assigned workers": workerIds,
        "assignment reference": reference
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int saveHullProject(object user, string requestId,
    string location, int duration, mapping plan, mapping workerIds,
    string blueprintId, string yardType, string reference)
{
    int started = time();
    mapping project = hullProjectData(requestId, blueprintId, yardType,
        location, duration, started, plan, workerIds, reference);
    user->updateHullConstructionMaterials(location, plan, 1);
    user->updateHullConstructionProject(requestId, project);
    call_out("completeHullConstruction", duration, user, requestId, started);
    int ret = 1;
    if (interactive(user) && !persistHullOwner(user))
    {
        ret = 0;
        user->updateHullConstructionProject(requestId, ([]));
        user->updateHullConstructionMaterials(location, plan, 0);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int beginNewHullProject(object user, string requestId,
    string blueprintId, string yardType, string location, int duration,
    mapping materialRequirements, mapping assignedWorkers)
{
    int ret = 0;
    string reference = "hull construction:" + requestId;
    mapping context = hullProjectContext(user, blueprintId, yardType,
        location, duration, materialRequirements, assignedWorkers);
    mapping reservation = ([ "valid": 0, "worker ids": ([]),
        "reserved": ({}) ]);

    if (context["valid"])
    {
        reservation = reserveHullProjectWorkers(user, assignedWorkers,
            reference);
        if (reservation["valid"])
        {
            mapping currentPlan = hullMaterialPlan(user, location,
                materialRequirements);
            if (sizeof(currentPlan))
            {
                ret = saveHullProject(user, requestId, location, duration,
                    currentPlan, reservation["worker ids"], blueprintId,
                    yardType, reference);
            }
        }
        if (!ret)
        {
            releaseReservedHullWorkers(user, reservation["reserved"],
                reference);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int beginHullConstructionProject(object user,
    string requestId, string blueprintId, string yardType, string location,
    int duration, mapping materialRequirements, mapping assignedWorkers)
{
    int ret = 0;
    mapping existing = objectp(user) &&
        function_exists("getHullConstructionProject", user) ?
        user->getHullConstructionProject(requestId) : ([]);
    if (mappingp(existing) && sizeof(existing))
    {
        ret = existing["blueprint"] == blueprintId &&
            existing["location"] == location;
    }
    else if (validHullProjectRequest(user, requestId, blueprintId, yardType,
        location, duration, materialRequirements, assignedWorkers))
    {
        ret = beginNewHullProject(user, requestId, blueprintId, yardType,
            location, duration, materialRequirements, assignedWorkers);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validCreatedHullVehicle(object vehicle, mapping project)
{
    return objectp(vehicle) &&
        vehicle->query("vehicle type") == project["blueprint"] &&
        vehicle->getLocation() == project["location"] &&
        mappingp(vehicle->getBlueprint()) &&
        sizeof(vehicle->getBlueprint());
}

/////////////////////////////////////////////////////////////////////////////
private nomask object createHullVehicle(object user, mapping project,
    string requestId)
{
    object vehicle = findHullVehicleForRequest(user, requestId);
    if (!objectp(vehicle))
    {
        object vehicleService = getService("vehicle");
        mapping blueprint = vehicleService->queryVehicleBlueprint(
            project["blueprint"]);
        mixed errors = catch(vehicle = user->addVehicle(project["blueprint"],
            project["location"]); nolog);
        if (!errors && objectp(vehicle) &&
            mappingp(blueprint) && sizeof(blueprint))
        {
            errors = catch(vehicle->set("hull construction request",
                requestId); nolog);
            if (!errors)
            {
                errors = catch(vehicle->initializeVehicle(blueprint); nolog);
            }
            if (errors || !validCreatedHullVehicle(vehicle, project))
            {
                user->removeVehicle(vehicle);
                vehicle = 0;
            }
        }
        else if (objectp(vehicle))
        {
            user->removeVehicle(vehicle);
            vehicle = 0;
        }
    }
    return vehicle;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreHullProjectAfterFailedSave(object user,
    mapping project, object vehicle, string requestId, int started)
{
    project["status"] = "in progress";
    m_delete(project, "completed");
    m_delete(project, "delivered vehicle");
    user->updateHullConstructionProject(requestId, project);
    user->removeVehicle(vehicle);
    foreach (string role, string *workerIds in project["assigned workers"])
    {
        foreach (string workerId in workerIds)
        {
            getService("domain")->assignHenchmanToDutyForPlayer(user,
                workerId, "hull construction",
                project["assignment reference"]);
        }
    }
    call_out("completeHullConstruction", 60, user, requestId, started);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int finishHullProject(object user, mapping project,
    string requestId, int started)
{
    int ret = 0;
    object vehicle = createHullVehicle(user, project, requestId);
    if (objectp(vehicle))
    {
        project["status"] = "complete";
        project["completed"] = time();
        project["delivered vehicle"] = vehicle->query("name");
        user->updateHullConstructionProject(requestId, project);
        releaseHullProjectWorkers(user, project);
        if (!interactive(user) || persistHullOwner(user))
        {
            ret = 1;
        }
        else
        {
            restoreHullProjectAfterFailedSave(user, project, vehicle,
                requestId, started);
        }
    }
    else
    {
        call_out("completeHullConstruction", 60, user, requestId, started);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int completeHullConstruction(object user, string requestId,
    int started)
{
    int ret = 0;
    mapping project = objectp(user) &&
        function_exists("getHullConstructionProject", user) ?
        user->getHullConstructionProject(requestId) : ([]);
    if (mappingp(project) && sizeof(project) &&
        project["status"] == "in progress" &&
        project["construction started"] == started)
    {
        int remaining = project["construction completion"] - time();
        if (remaining > 0)
        {
            call_out("completeHullConstruction", remaining, user, requestId,
                started);
        }
        else
        {
            ret = finishHullProject(user, project, requestId, started);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validHullProjectForReconciliation(mapping project)
{
    return mappingp(project) && project["status"] == "in progress" &&
        stringp(project["blueprint"]) && stringp(project["location"]) &&
        stringp(project["assignment reference"]) &&
        intp(project["construction started"]) &&
        intp(project["construction completion"]) &&
        mappingp(project["assigned workers"]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreHullProjectWorkers(object user, mapping project)
{
    string reference = project["assignment reference"];
    foreach (string role, string *workerIds in project["assigned workers"])
    {
        foreach (string workerId in workerIds)
        {
            getService("domain")->assignHenchmanToDutyForPlayer(user,
                workerId, "hull construction", reference);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void reconcileHullConstructionProjects(object user)
{
    mapping projects = objectp(user) &&
        function_exists("getHullConstructionProjects", user) ?
        user->getHullConstructionProjects("") : ([]);
    foreach (string requestId, mapping project in projects)
    {
        if (validHullProjectForReconciliation(project))
        {
            restoreHullProjectWorkers(user, project);
            if (objectp(findHullVehicleForRequest(user, requestId)))
            {
                project["construction completion"] = time();
                user->updateHullConstructionProject(requestId, project);
            }
            call_out("completeHullConstruction",
                (project["construction completion"] > time()) ?
                    project["construction completion"] - time() : 1,
                user, requestId, project["construction started"]);
        }
    }
}

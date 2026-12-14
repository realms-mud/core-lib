//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
protected nomask string *validateHullPrerequisites(object user,
    mapping prerequisites)
{
    string *blockers = ({});

    foreach (string key, mapping prerequisite in prerequisites)
    {
        int satisfied = 0;
        if (mappingp(prerequisite) && member(prerequisite, "type"))
        {
            if (prerequisite["type"] == "skill" &&
                member(prerequisite, "value") &&
                objectp(user) && function_exists("getSkill", user))
            {
                satisfied = user->getSkill(key) >= prerequisite["value"];
            }
            else if (prerequisite["type"] == "research" &&
                objectp(user) && function_exists("isResearched", user))
            {
                satisfied = user->isResearched(key);
            }
        }
        if (!satisfied)
        {
            blockers += ({ key });
        }
    }
    return blockers;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *validateHullMaterials(mapping requirements,
    mapping availableMaterials)
{
    string *blockers = ({});

    foreach (string material, int quantity in requirements)
    {
        if (!mappingp(availableMaterials) ||
            !member(availableMaterials, material) ||
            !intp(availableMaterials[material]) ||
            availableMaterials[material] < quantity)
        {
            blockers += ({ material });
        }
    }
    return blockers;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validHullWorker(string role, string workerId,
    string workerType, object worker, mapping localWorkers,
    mapping claimedWorkers)
{
    return objectp(worker) && member(localWorkers, workerId) &&
        localWorkers[workerId] == worker &&
        function_exists("activity", worker) &&
        worker->activity() == "idle" &&
        (!function_exists("dutyAssignment", worker) ||
            !mappingp(worker->dutyAssignment())) &&
        workerType == role &&
        !member(claimedWorkers, workerId);
}

/////////////////////////////////////////////////////////////////////////////
private nomask string *validateHullRoleWorkers(string role, int quantity,
    mapping assignments, mapping localWorkers, mapping claimedWorkers)
{
    string *blockers = ({});
    if (sizeof(assignments) != quantity)
    {
        blockers += ({ role });
    }
    foreach (string workerId, mapping assignment in assignments)
    {
        object worker = mappingp(assignment) &&
            member(assignment, "object") ? assignment["object"] : 0;
        string workerType = objectp(worker) &&
            function_exists("type", worker) ? worker->type() : 0;
        if (!validHullWorker(role, workerId, workerType, worker,
            localWorkers, claimedWorkers))
        {
            blockers += ({ role });
        }
        else
        {
            claimedWorkers[workerId] = 1;
        }
    }
    return blockers;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string *validateHullWorkers(object user, string location,
    mapping requirements, mapping assignedWorkers)
{
    string *blockers = ({});
    mapping localWorkers = (objectp(user) && stringp(location) &&
        function_exists("getHenchmenAtLocation", user)) ?
        user->getHenchmenAtLocation(location) : ([]);
    mapping claimedWorkers = ([]);

    foreach (string role, int quantity in requirements)
    {
        mapping assignments = mappingp(assignedWorkers) &&
            member(assignedWorkers, role) &&
            mappingp(assignedWorkers[role]) ?
            assignedWorkers[role] : ([]);
        blockers += validateHullRoleWorkers(role, quantity, assignments,
            localWorkers, claimedWorkers);
    }
    if (mappingp(assignedWorkers))
    {
        foreach (string role in m_indices(assignedWorkers))
        {
            if (!member(requirements, role))
            {
                blockers += ({ role });
            }
        }
    }
    return blockers;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string hullMaterialClass(string itemBlueprint)
{
    string ret = "";
    object materials = getService("materials");
    if (stringp(itemBlueprint) && materials)
    {
        string materialName = regreplace(itemBlueprint, "^.*/", "", 1);
        materialName = regreplace(materialName, "\\.c$", "", 1);
        materialName = regreplace(materialName, "-", " ", 1);
        mapping data = materials->getMaterialData(materialName);
        if (mappingp(data) && stringp(data["class"]))
        {
            ret = data["class"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int isRegisteredHullMaterial(object user, string item)
{
    object warehouseService = getService("warehouse");
    return objectp(user) && objectp(warehouseService) &&
        warehouseService->isRegisteredWarehouseCommodity(user, item);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int hullConstructionDuration(object user,
    mapping blueprint, mapping construction)
{
    int ret = mappingp(construction) &&
        intp(construction["duration"]) ? construction["duration"] : 0;
    string action = mappingp(blueprint) ?
        blueprint["facility action"] : 0;
    if (ret > 0 && stringp(action) && sizeof(action))
    {
        int bonus = getService("domain")->
            getDomainFacilityActionDurationBonusForPlayer(user, action);
        if (bonus > 0 && bonus < 100)
        {
            ret = ret * (100 - bonus) / 100;
            ret = ret > 0 ? ret : 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping availableHullMaterials(object user, string location)
{
    mapping ret = ([]);
    if (objectp(user) && function_exists("getWarehouse", user))
    {
        mapping warehouse = user->getWarehouse(location);
        mapping stock = mappingp(warehouse) &&
            mappingp(warehouse["inventory"]) ?
            warehouse["inventory"] : ([]);
        foreach (string itemBlueprint in m_indices(stock))
        {
            string materialClass = hullMaterialClass(itemBlueprint);
            int isRegistered = isRegisteredHullMaterial(user, itemBlueprint);
            if (isRegistered && sizeof(materialClass) &&
                intp(stock[itemBlueprint]) && stock[itemBlueprint] > 0)
            {
                ret[materialClass] = member(ret, materialClass) ?
                    ret[materialClass] + stock[itemBlueprint] :
                    stock[itemBlueprint];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping availableHullWorkers(object user, string location,
    mapping requirements)
{
    mapping ret = ([]);
    mapping localWorkers = objectp(user) &&
        function_exists("getHenchmenAtLocation", user) ?
        user->getHenchmenAtLocation(location) : ([]);
    foreach (string role, int quantity in requirements)
    {
        ret[role] = ([]);
        string *workerIds = sort_array(m_indices(localWorkers),
            (: $1 > $2 :));
        foreach (string workerId in workerIds)
        {
            object worker = localWorkers[workerId];
            if (sizeof(ret[role]) < quantity && objectp(worker) &&
                function_exists("type", worker) &&
                function_exists("activity", worker) &&
                worker->type() == role && worker->activity() == "idle" &&
                (!function_exists("dutyAssignment", worker) ||
                    !mappingp(worker->dutyAssignment())))
            {
                ret[role][workerId] = ([ "object": worker ]);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask object findEligibleVehicleConstructionYard(object user)
{
    object ret = 0;
    object room = objectp(user) ? environment(user) : 0;
    if (objectp(room))
    {
        if (function_exists("queryVehicleConstructionYardType", room))
        {
            ret = room;
        }
        else
        {
            foreach (object element in all_inventory(room))
            {
                if (!objectp(ret) && objectp(element) &&
                    function_exists("queryVehicleConstructionYardType",
                        element))
                {
                    ret = element;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int yardIsAvailableToUser(object user, object yard)
{
    object room = objectp(user) ? environment(user) : 0;
    return objectp(room) && objectp(yard) &&
        (yard == room || environment(yard) == room);
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
virtual inherit "/lib/services/vehicle-management-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
private nomask int isEligibleVehicleCrewMember(object user, object vehicle,
    string henchmanId, object worker)
{
    int ret = objectp(user) && objectp(vehicle) &&
        stringp(henchmanId) && sizeof(henchmanId) && objectp(worker);
    if (ret)
    {
        ret = function_exists("rosterId", worker) &&
            function_exists("location", worker) &&
            function_exists("activity", worker) &&
            function_exists("dutyAssignment", worker);
    }
    if (ret)
    {
        mapping assignment = worker->dutyAssignment();
        string location = vehicle->query("home location");
        if (!stringp(location) || !sizeof(location))
        {
            location = vehicle->getLocation();
        }
        ret = worker->rosterId() == henchmanId &&
            stringp(location) && sizeof(location) &&
            worker->location() == location &&
            worker->activity() == "vehicle crew" &&
            mappingp(assignment) &&
            assignment["duty"] == "vehicle crew" &&
            assignment["reference"] == "vehicle crew:" + henchmanId;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int crewMappingsMatch(mapping expected, mapping actual)
{
    int ret = mappingp(expected) && mappingp(actual) &&
        sizeof(expected) == sizeof(actual);
    if (ret)
    {
        foreach (mixed slot, mixed henchmanId in expected)
        {
            if (!member(actual, slot) || actual[slot] != henchmanId)
            {
                ret = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int vehicleCrewCanBeInspected(object vehicle)
{
    return objectp(vehicle) && function_exists("getCrew", vehicle) &&
        function_exists("getBlueprint", vehicle) &&
        function_exists("getLocation", vehicle) &&
        function_exists("set", vehicle);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping vehicleCrewSlots(object vehicle)
{
    mapping blueprint = vehicle->getBlueprint();
    return mappingp(blueprint) && mappingp(blueprint["slots"]) ?
        blueprint["slots"] : ([]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask void collectVehicleCrewReferences(object user,
    object vehicle, int vehicleIndex, mapping retainedVehicleIndices,
    mapping retainedSlots)
{
    mapping crew = vehicle->getCrew();
    mapping slots = vehicleCrewSlots(vehicle);
    string *crewSlots = filter(m_indices(crew), (: stringp($1) :));
    crewSlots = sort_array(crewSlots, (: $1 < $2 :));
    foreach (string slot in crewSlots)
    {
        mixed henchmanId = crew[slot];
        if (member(slots, slot) && slots[slot] == "henchman" &&
            stringp(henchmanId) && sizeof(henchmanId) &&
            !member(retainedVehicleIndices, henchmanId))
        {
            object worker = user->getHenchmanById(henchmanId);
            if (isEligibleVehicleCrewMember(user, vehicle, henchmanId,
                worker))
            {
                retainedVehicleIndices[henchmanId] = vehicleIndex;
                retainedSlots[henchmanId] = slot;
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void reportCrewInspectionFailure(mapping ret,
    int vehicleIndex, string message)
{
    ret["success"] = 0;
    ret["issues"] += ({ sprintf(message, vehicleIndex) });
}

/////////////////////////////////////////////////////////////////////////////
private nomask void collectRetainedVehicleCrew(object user,
    object *ownedVehicles, mapping ret, mapping retainedVehicleIndices,
    mapping retainedSlots)
{
    for (int index = 0; index < sizeof(ownedVehicles); index++)
    {
        object vehicle = ownedVehicles[index];
        if (vehicleCrewCanBeInspected(vehicle))
        {
            mapping crew = vehicle->getCrew();
            if (mappingp(crew))
            {
                collectVehicleCrewReferences(user, vehicle, index,
                    retainedVehicleIndices, retainedSlots);
            }
            else
            {
                reportCrewInspectionFailure(ret, index,
                    "Vehicle %d has invalid crew data.");
            }
        }
        else
        {
            reportCrewInspectionFailure(ret, index,
                "Vehicle %d cannot be inspected for crew.");
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int isRetainedCrewReference(mixed slot, mixed henchmanId,
    mapping slots, mapping retainedVehicleIndices, mapping retainedSlots,
    int vehicleIndex)
{
    return stringp(slot) && member(slots, slot) &&
        slots[slot] == "henchman" && stringp(henchmanId) &&
        sizeof(henchmanId) && member(retainedVehicleIndices, henchmanId) &&
        retainedVehicleIndices[henchmanId] == vehicleIndex &&
        retainedSlots[henchmanId] == slot;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int releaseStaleCrewDuty(object user, mixed henchmanId,
    object worker, int hasRetainedAssignment, mapping ret)
{
    int mayRemove = 1;
    mapping assignment = objectp(worker) &&
        function_exists("dutyAssignment", worker) ?
        worker->dutyAssignment() : 0;
    int hasMatchingDuty = objectp(worker) && !hasRetainedAssignment &&
        mappingp(assignment) && assignment["duty"] == "vehicle crew" &&
        assignment["reference"] == "vehicle crew:" + henchmanId;

    if (hasMatchingDuty &&
        (!function_exists("activity", worker) ||
            !function_exists("releaseDuty", worker) ||
            worker->activity() != "vehicle crew" ||
            !worker->releaseDuty("vehicle crew",
                "vehicle crew:" + henchmanId)))
    {
        mayRemove = 0;
        ret["success"] = 0;
        ret["issues"] += ({ sprintf("Could not safely release stale "
            "vehicle crew duty for %O.", henchmanId) });
    }
    return mayRemove;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void removeStaleCrewReference(object user, object vehicle,
    mixed slot, mixed henchmanId, mapping cleanedCrew, int vehicleIndex,
    mapping retainedVehicleIndices, mapping ret, int *changeCounts)
{
    if (objectp(henchmanId))
    {
        ret["success"] = 0;
        ret["issues"] += ({ sprintf("Vehicle %d crew slot %O has an "
            "unresolved object reference.", vehicleIndex, slot) });
    }
    else
    {
        object worker = stringp(henchmanId) && sizeof(henchmanId) ?
            user->getHenchmanById(henchmanId) : 0;
        int retained = stringp(henchmanId) &&
            member(retainedVehicleIndices, henchmanId);
        if (releaseStaleCrewDuty(user, henchmanId, worker, retained, ret))
        {
            m_delete(cleanedCrew, slot);
            changeCounts[0] = 1;
            ret["removed"]++;
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void cleanVehicleCrew(object user, object vehicle,
    int vehicleIndex, mapping retainedVehicleIndices, mapping retainedSlots,
    mapping ret)
{
    mapping crew = vehicle->getCrew();
    mapping slots = vehicleCrewSlots(vehicle);
    mapping cleanedCrew = crew + ([]);
    int *changeCounts = ({ 0 });
    foreach (mixed slot, mixed henchmanId in crew)
    {
        if (isRetainedCrewReference(slot, henchmanId, slots,
            retainedVehicleIndices, retainedSlots, vehicleIndex))
        {
            ret["preserved"]++;
        }
        else
        {
            removeStaleCrewReference(user, vehicle, slot, henchmanId,
                cleanedCrew, vehicleIndex, retainedVehicleIndices, ret,
                changeCounts);
        }
    }
    if (changeCounts[0])
    {
        int setResult = vehicle->set("crew", cleanedCrew);
        mapping updatedCrew = vehicle->getCrew();
        if (!setResult || !crewMappingsMatch(cleanedCrew, updatedCrew))
        {
            ret["success"] = 0;
            ret["issues"] += ({ sprintf("Could not verify stale crew "
                "references were cleared from vehicle %d.", vehicleIndex) });
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void cleanOwnedVehicleCrew(object user,
    object *ownedVehicles, mapping retainedVehicleIndices,
    mapping retainedSlots, mapping ret)
{
    for (int index = 0; index < sizeof(ownedVehicles); index++)
    {
        object vehicle = ownedVehicles[index];
        if (vehicleCrewCanBeInspected(vehicle) &&
            mappingp(vehicle->getCrew()))
        {
            cleanVehicleCrew(user, vehicle, index, retainedVehicleIndices,
                retainedSlots, ret);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping reconcileVehicleCrew(object user,
    object *ownedVehicles)
{
    mapping ret = ([
        "success": objectp(user) &&
            function_exists("getHenchmanById", user) &&
            pointerp(ownedVehicles),
        "removed": 0,
        "preserved": 0,
        "issues": ({})
    ]);
    mapping retainedVehicleIndices = ([]);
    mapping retainedSlots = ([]);
    if (ret["success"])
    {
        collectRetainedVehicleCrew(user, ownedVehicles, ret,
            retainedVehicleIndices, retainedSlots);
        cleanOwnedVehicleCrew(user, ownedVehicles, retainedVehicleIndices,
            retainedSlots, ret);
    }
    else
    {
        ret["issues"] += ({ "Invalid user or vehicle list." });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int assignCrewDuty(object user, object vehicle, string slot,
    string henchmanId)
{
    int ret = 0;
    string reference = "vehicle crew:" + henchmanId;
    int assigned = getService("domain")->assignHenchmanToDutyForPlayer(
        user, henchmanId, "vehicle crew", reference);
    mapping crew = vehicle->getCrew();
    string previousId = member(crew, slot) ? crew[slot] : 0;

    if (assigned && stringp(previousId) && previousId != henchmanId &&
        !getService("domain")->releaseHenchmanDutyForPlayer(user,
            previousId, "vehicle crew", "vehicle crew:" + previousId))
    {
        getService("domain")->releaseHenchmanDutyForPlayer(user, henchmanId,
            "vehicle crew", reference);
        assigned = 0;
    }
    if (assigned)
    {
        vehicle->assignHenchman(slot, henchmanId);
        ret = vehicle->getCrew()[slot] == henchmanId;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int assignCrewMember(object user, object vehicle,
    string slot, string henchmanId, string location)
{
    int ret = 0;
    mapping blueprint = objectp(vehicle) ?
        getService("vehicle")->queryVehicleBlueprint(
            vehicle->query("vehicle type")) : ([]);
    mapping slots = mappingp(blueprint) && member(blueprint, "slots") ?
        blueprint["slots"] : ([]);
    if (objectp(user) && objectp(vehicle) && stringp(slot) &&
        stringp(henchmanId) && member(slots, slot) &&
        slots[slot] == "henchman" &&
        vehicleBelongsToUserAtLocation(user, vehicle, location) &&
        (!stringp(vehicle->query("home location")) ||
            vehicle->query("home location") == location))
    {
        mapping workers = user->getHenchmenAtLocation(location);
        if (member(workers, henchmanId) && objectp(workers[henchmanId]) &&
            workers[henchmanId]->activity() == "idle")
        {
            if (!stringp(vehicle->query("home location")) ||
                !sizeof(vehicle->query("home location")))
            {
                vehicle->set("home location", location);
            }
            ret = assignCrewDuty(user, vehicle, slot, henchmanId);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int unassignCrewMember(object user, object vehicle,
    string slot, string location)
{
    int ret = 0;
    mapping blueprint = objectp(vehicle) ?
        getService("vehicle")->queryVehicleBlueprint(
            vehicle->query("vehicle type")) : ([]);
    mapping slots = mappingp(blueprint) && member(blueprint, "slots") ?
        blueprint["slots"] : ([]);
    mapping crew = objectp(vehicle) ? vehicle->getCrew() : ([]);
    if (objectp(user) && objectp(vehicle) && stringp(slot) &&
        member(slots, slot) && slots[slot] == "henchman" &&
        member(crew, slot) &&
        vehicleBelongsToUserAtLocation(user, vehicle, location))
    {
        string henchmanId = crew[slot];
        object worker = stringp(henchmanId) ?
            user->getHenchmanById(henchmanId) : 0;
        int released = !objectp(worker) ||
            getService("domain")->releaseHenchmanDutyForPlayer(user,
                henchmanId, "vehicle crew",
                "vehicle crew:" + henchmanId);
        if (released)
        {
            vehicle->unassignHenchman(slot);
            ret = !member(vehicle->getCrew(), slot);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hireCrewMember(object user, string location,
    string crewType, int cost)
{
    int ret = 0;
    if (objectp(user) && stringp(location) && sizeof(location) &&
        member(({ "sailor", "marine" }), crewType) > -1 &&
        intp(cost) && cost > 0 &&
        getService("trading")->getTradingCash(user) >= cost)
    {
        object domain = getService("domain");
        string gender = random(2) ? "female" : "male";
        mapping data = ([
            "name": domain->getName(gender),
            "house": domain->getFamilyName(),
            "gender": gender,
            "type": crewType,
            "persona": "swordsman",
            "level": 5,
            "activity": "idle"
        ]);
        object worker = user->addHenchman(location, data);
        if (objectp(worker))
        {
            user->addCash(-cost);
            ret = 1;
        }
    }
    return ret;
}

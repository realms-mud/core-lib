//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
protected nomask int checkPrerequisites(object user, mapping prereqs)
{
    int canDo = 1;
    foreach(string key in m_indices(prereqs))
    {
        if (mappingp(prereqs[key]) && member(prereqs[key], "type"))
        {
            if (prereqs[key]["type"] == "skill" &&
                member(prereqs[key], "value"))
            {
                canDo &&= user->getSkill(key) >= prereqs[key]["value"];
            }
            else if (prereqs[key]["type"] == "research")
            {
                canDo &&= user->isResearched(key);
            }
        }
    }
    return canDo;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int vehicleBelongsToUserAtLocation(object user,
    object vehicle, string location)
{
    int result = 0;
    int journeyUnavailable = objectp(user) &&
        getService("travel")->isVehicleOnPendingJourney(user, vehicle);
    int dispatchUnavailable = objectp(user) && objectp(vehicle) &&
        getService("holdingFleetDispatch")->
            isVehicleLockedForDispatch(user, vehicle);
    if (objectp(user) && objectp(vehicle) && stringp(location) &&
        vehicle->getLocation() == location && !journeyUnavailable &&
        !dispatchUnavailable)
    {
        object *vehicles = user->getVehiclesAtLocation(location);
        result = member(vehicles, vehicle) > -1;
    }
    return result;
}

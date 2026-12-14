//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit
    "/lib/services/travel-sub-services/validation.c";
virtual inherit
    "/lib/services/travel-sub-services/encounter-resolution.c";

/////////////////////////////////////////////////////////////////////////////
private nomask mapping journeyForOwner(object user)
{
    mapping ret = ([]);
    if (objectp(user) &&
        function_exists("getTravelJourneyState", user))
    {
        ret = user->getTravelJourneyState();
    }
    return mappingp(ret) ? ret : ([]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int setJourneyForOwner(object user, mapping journey)
{
    return objectp(user) &&
        function_exists("setTravelJourneyState", user) &&
        user->setTravelJourneyState(journey);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistJourneyOwner(object user)
{
    return objectp(user) &&
        function_exists("persistTraderStateForService", user) &&
        user->persistTraderStateForService();
}

/////////////////////////////////////////////////////////////////////////////
private nomask object vehicleForJourney(object user, mapping journey)
{
    object ret = 0;
    int vehicleIndex = -1;
    object *fleet = objectp(user) &&
        function_exists("getVehicles", user) ? user->getVehicles() : ({});

    if (mappingp(journey) &&
        sscanf(journey["vehicle id"], "vehicle-%d", vehicleIndex) == 1 &&
        vehicleIndex >= 0 && vehicleIndex < sizeof(fleet))
    {
        ret = fleet[vehicleIndex];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPendingJourney(object user)
{
    mapping ret = ([]);
    mapping journey = journeyForOwner(user);
    if (activeJourney(journey))
    {
        ret = journey;
    }
    return copyTravelValue(ret);
}

/////////////////////////////////////////////////////////////////////////////
public nomask object getJourneyVehicle(object user, string requestId)
{
    mapping journey = journeyForOwner(user);
    object ret = 0;

    if (mappingp(journey) && journey["request id"] == requestId &&
        stringp(journey["vehicle id"]))
    {
        ret = vehicleForJourney(user, journey);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isVehicleOnPendingJourney(object user, object vehicle)
{
    mapping journey = journeyForOwner(user);
    return activeJourney(journey) && objectp(vehicle) &&
        getJourneyVehicle(user, journey["request id"]) == vehicle;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int journeyCanBegin(object user, string requestId,
    string origin, string destination, mapping routeInfo, int travelCost,
    object vehicle, mapping eventData, mapping currentJourney,
    int vehicleIndex, int departureMinute, int cash, int hasEvent)
{
    return stringp(requestId) && sizeof(requestId) &&
        stringp(origin) && sizeof(origin) &&
        stringp(destination) && sizeof(destination) &&
        mappingp(routeInfo) && stringp(routeInfo["type"]) &&
        intp(routeInfo["days"]) && routeInfo["days"] >= 0 &&
        intp(routeInfo["danger"]) && routeInfo["danger"] >= 0 &&
        routeInfo["danger"] <= 100 && intp(travelCost) &&
        travelCost >= 0 && mappingp(eventData) &&
        (!hasEvent || validTravelEventData(eventData)) &&
        !activeJourney(currentJourney) &&
        objectp(user) && user->getCurrentLocation() == origin &&
        departureMinute >= 0 && cash >= travelCost && vehicleIndex >= 0 &&
        objectp(vehicle) && vehicle->getLocation() == origin;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping newJourneyState(string requestId, string origin,
    string destination, mapping routeInfo, int travelCost,
    int vehicleIndex, int departureMinute, mapping eventData, int hasEvent)
{
    return ([
        "request id": requestId,
        "status": hasEvent ? "encounter" : "departed",
        "origin": origin,
        "destination": destination,
        "route info": copyTravelValue(routeInfo),
        "travel cost": travelCost,
        "vehicle id": sprintf("vehicle-%d", vehicleIndex),
        "arrival minute": departureMinute + (routeInfo["days"] * 1440),
        "event data": copyTravelValue(eventData)
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int saveNewJourney(object user, mapping journey,
    mapping previousJourney, int cash, int travelCost)
{
    int ret = 0;

    setJourneyForOwner(user, journey);
    user->setTravelJourneyCash(cash - travelCost);
    ret = 1;
    if (!persistJourneyOwner(user))
    {
        user->setTravelJourneyCash(cash);
        setJourneyForOwner(user, previousJourney);
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int beginJourney(object user, string requestId, string origin,
    string destination, mapping routeInfo, int travelCost, object vehicle,
    mapping eventData)
{
    int ret = 0;
    mapping previousJourney = journeyForOwner(user);
    object *fleet = objectp(user) &&
        function_exists("getVehicles", user) ? user->getVehicles() : ({});
    int vehicleIndex = member(fleet, vehicle);
    mapping currentJourney = journeyForOwner(user);
    int hasEvent = mappingp(eventData) && sizeof(eventData);
    object calendar = getService("environment");
    int departureMinute = objectp(calendar) ?
        calendar->worldMinute() : -1;
    int cash = objectp(user) &&
        function_exists("getTravelJourneyCash", user) ?
        user->getTravelJourneyCash() : -1;

    if (journeyCanBegin(user, requestId, origin, destination, routeInfo,
        travelCost, vehicle, eventData, currentJourney, vehicleIndex,
        departureMinute, cash, hasEvent))
    {
        mapping journey = newJourneyState(requestId, origin, destination,
            routeInfo, travelCost, vehicleIndex, departureMinute, eventData,
            hasEvent);
        ret = saveNewJourney(user, journey, previousJourney, cash,
            travelCost);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int recordJourneyEventResult(object user, string requestId,
    int continues)
{
    int ret = 0;
    mapping journey = journeyForOwner(user);

    if (stringp(requestId) && journey["request id"] == requestId &&
        journey["status"] == "encounter" &&
        intp(continues) && (continues == 0 || continues == 1))
    {
        journey["status"] = "event resolved";
        journey["continues"] = continues;
        setJourneyForOwner(user, journey);
        ret = 1;
        if (!persistJourneyOwner(user))
        {
            ret = -1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int journeyEncounterRound(mapping journey)
{
    int ret = 1;
    if (intp(journey["encounter round"]) &&
        journey["encounter round"] > 0)
    {
        ret = journey["encounter round"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int journeyEnemyStrength(mapping journey)
{
    int ret = 0;
    if (mappingp(journey["route info"]) &&
        intp(journey["route info"]["danger"]))
    {
        ret = 3 + journey["route info"]["danger"] / 40;
    }
    if (intp(journey["enemy strength"]) &&
        journey["enemy strength"] > 0)
    {
        ret = journey["enemy strength"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validEncounterCommit(mapping journey, string requestId,
    string eventType, string order, mapping result, int round,
    int enemyStrength)
{
    return stringp(requestId) && journey["request id"] == requestId &&
        journey["status"] == "encounter" &&
        member(({ "pirates", "bandits" }), eventType) >= 0 &&
        mappingp(journey["event data"]) &&
        journey["event data"]["type"] == eventType &&
        member(({ "engage", "guard", "retreat" }), order) >= 0 &&
        validTravelEncounterResult(result) &&
        result["order"] == order &&
        (!member(result, "round") || result["round"] == round) &&
        (!member(result, "enemy strength before") ||
            result["enemy strength before"] == enemyStrength);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping committedEncounterResult(mapping result, int round,
    int enemyStrength)
{
    mapping ret = copyTravelValue(result);
    ret["round"] = round;
    if (!member(ret, "enemy strength before"))
    {
        ret["enemy strength before"] = enemyStrength;
        ret["enemy strength after"] = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int saveEncounterCommit(object user, mapping journey,
    mapping previousJourney)
{
    int ret = 1;
    setJourneyForOwner(user, journey);
    if (!persistJourneyOwner(user))
    {
        setJourneyForOwner(user, previousJourney);
        ret = -1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int commitJourneyEncounterResult(object user,
    string requestId, string eventType, string order, mapping result)
{
    int ret = 0;
    mapping journey = journeyForOwner(user);
    mapping previousJourney = copyTravelValue(journey);
    int round = journeyEncounterRound(journey);
    int enemyStrength = journeyEnemyStrength(journey);

    if (validEncounterCommit(journey, requestId, eventType, order, result,
        round, enemyStrength))
    {
        mapping committedResult =
            committedEncounterResult(result, round, enemyStrength);
        journey["encounter round"] = round;
        journey["enemy strength"] = enemyStrength;
        journey["status"] = "event resolved";
        journey["continues"] = committedResult["continues"];
        journey["encounter order"] = order;
        journey["encounter result"] = committedResult;
        ret = saveEncounterCommit(user, journey, previousJourney);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int journeyContinuesEncounter(mapping result)
{
    return result["continues"] &&
        member(({ "engage", "guard" }), result["order"]) >= 0 &&
        intp(result["enemy strength after"]) &&
        result["enemy strength after"] > 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed *recordEncounterRound(mapping journey, mapping result,
    int round)
{
    mixed *ret = pointerp(journey["encounter rounds"]) ?
        journey["encounter rounds"] : ({});
    int roundRecorded = 0;

    foreach (mapping previousResult in ret)
    {
        if (previousResult["round"] == round)
        {
            roundRecorded = 1;
        }
    }
    if (!roundRecorded)
    {
        ret += ({ copyTravelValue(result) });
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void updateJourneyAfterEncounter(mapping journey,
    mapping result, int round)
{
    journey["encounter rounds"] =
        recordEncounterRound(journey, result, round);
    journey["enemy strength"] = result["enemy strength after"];
    journey["encounter round"] = journeyContinuesEncounter(result) ?
        round + 1 : round;
    if (journeyContinuesEncounter(result))
    {
        journey["status"] = "encounter";
    }
    journey["continues"] = result["continues"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask int applyEncounterResultToVehicle(object vehicle,
    string requestId, mapping result, int round)
{
    int ret = 0;
    if (objectp(vehicle) &&
        function_exists("applyTravelEncounterResult", vehicle))
    {
        ret = vehicle->applyTravelEncounterResult(
            sprintf("%s:encounter:%d", requestId, round),
            copyTravelValue(result));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int applyJourneyEncounterResult(object user, string requestId)
{
    int ret = 0;
    int round = 1;
    mapping journey = journeyForOwner(user);
    mapping previousJourney = copyTravelValue(journey);
    mapping result = mappingp(journey["encounter result"]) ?
        journey["encounter result"] : ([]);
    object vehicle = getJourneyVehicle(user, requestId);

    if (intp(result["round"]) && result["round"] > 0)
    {
        round = result["round"];
    }
    if (stringp(requestId) && journey["request id"] == requestId &&
        journey["status"] == "event resolved" &&
        validTravelEncounterResult(result) &&
        objectp(vehicle) &&
        function_exists("applyTravelEncounterResult", vehicle))
    {
        ret = applyEncounterResultToVehicle(vehicle, requestId, result,
            round);
        if (ret)
        {
            updateJourneyAfterEncounter(journey, result, round);
            setJourneyForOwner(user, journey);
            if (journeyContinuesEncounter(result))
            {
                ret = 2;
            }
            if (!persistJourneyOwner(user))
            {
                setJourneyForOwner(user, previousJourney);
                ret = -1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int journeyCanComplete(object user, mapping journey,
    object vehicle, object calendar, int arrived, string requestId)
{
    int ret = stringp(requestId) &&
        journey["request id"] == requestId &&
        intp(arrived) && (arrived == 0 || arrived == 1) &&
        (journey["status"] == "departed" ||
            journey["status"] == "event resolved" ||
            journey["status"] == "ready") &&
        objectp(vehicle);

    if (ret && arrived)
    {
        ret = user->getCurrentLocation() == journey["destination"] &&
            vehicle->getLocation() == journey["destination"] &&
            (journey["status"] == "departed" ||
                journey["status"] == "ready" ||
                journey["continues"] == 1) &&
            (!member(journey, "arrival minute") ||
                (objectp(calendar) &&
                 calendar->worldMinute() >= journey["arrival minute"]));
    }
    else if (ret)
    {
        ret = journey["status"] == "event resolved" &&
            journey["continues"] == 0 &&
            user->getCurrentLocation() == journey["origin"] &&
            vehicle->getLocation() == journey["origin"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistJourneyCompletion(object user, mapping journey,
    int arrived)
{
    int ret = 1;
    journey["status"] = arrived ? "arrived" : "failed";
    journey["completed"] = time();
    setJourneyForOwner(user, journey);
    if (!persistJourneyOwner(user))
    {
        ret = -1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int completeJourney(object user, string requestId, int arrived)
{
    int ret = 0;
    mapping journey = journeyForOwner(user);
    object vehicle = getJourneyVehicle(user, requestId);
    object calendar = getService("environment");

    if (journeyCanComplete(user, journey, vehicle, calendar, arrived,
        requestId))
    {
        int applied = member(journey, "encounter result") ?
            applyJourneyEncounterResult(user, requestId) : 1;
        if (applied == 1)
        {
            ret = persistJourneyCompletion(user, journeyForOwner(user),
                arrived);
        }
    }
    return ret;
}

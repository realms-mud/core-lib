//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit
    "/lib/services/travel-sub-services/validation.c";
virtual inherit
    "/lib/services/travel-sub-services/encounter-resolution.c";
virtual inherit
    "/lib/services/travel-sub-services/encounter-catalog.c";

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
        (!hasEvent || validTravelEventForUser(user, routeInfo, eventData)) &&
        !activeJourney(currentJourney) &&
        objectp(user) && user->getCurrentLocation() == origin &&
        departureMinute >= 0 && cash >= travelCost && vehicleIndex >= 0 &&
        objectp(vehicle) && vehicle->getLocation() == origin &&
        !getService("holdingFleetDispatch")->
            isVehicleLockedForDispatch(user, vehicle);
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping newJourneyState(string requestId, string origin,
    string destination, mapping routeInfo, int travelCost,
    int vehicleIndex, int departureMinute, mapping eventData, int hasEvent,
    mapping haulingOrder)
{
    mapping ret = ([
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
    if (mappingp(haulingOrder) && sizeof(haulingOrder))
    {
        ret["hauling order"] = copyTravelValue(haulingOrder);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int saveNewJourney(object user, mapping journey,
    mapping previousJourney, mapping previousCooldowns, int cash,
    int travelCost, int departureMinute)
{
    int ret = 0;
    mapping nextCooldowns = mappingp(previousCooldowns) ?
        copyTravelValue(previousCooldowns) : ([]);
    mapping eventData = mappingp(journey["event data"]) ?
        journey["event data"] : ([]);

    if (function_exists("setTravelEncounterCooldowns", user))
    {
        nextCooldowns = updatedTravelEncounterCooldowns(previousCooldowns,
            eventData, departureMinute);
    }

    ret = setJourneyForOwner(user, journey) &&
        user->setTravelJourneyCash(cash - travelCost) &&
        (!function_exists("setTravelEncounterCooldowns", user) ||
            user->setTravelEncounterCooldowns(nextCooldowns));
    if (ret)
    {
        ret = persistJourneyOwner(user);
    }
    if (!ret)
    {
        user->setTravelJourneyCash(cash);
        setJourneyForOwner(user, previousJourney);
        if (function_exists("setTravelEncounterCooldowns", user))
        {
            user->setTravelEncounterCooldowns(previousCooldowns);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int beginJourneyWithOrder(object user, string requestId,
    string origin,
    string destination, mapping routeInfo, int travelCost, object vehicle,
    mapping eventData, mapping haulingOrder)
{
    int ret = 0;
    mapping previousJourney = journeyForOwner(user);
    mapping previousCooldowns = objectp(user) &&
        function_exists("getTravelEncounterCooldowns", user) ?
        user->getTravelEncounterCooldowns() : ([]);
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
            hasEvent, haulingOrder);
        ret = saveNewJourney(user, journey, previousJourney,
            previousCooldowns, cash, travelCost, departureMinute);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int beginJourney(object user, string requestId, string origin,
    string destination, mapping routeInfo, int travelCost, object vehicle,
    mapping eventData)
{
    return beginJourneyWithOrder(user, requestId, origin, destination,
        routeInfo, travelCost, vehicle, eventData, ([]));
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping prepareHaulingOrder(object vehicle, string requestId,
    mapping policy)
{
    mapping ret = ([ "failure": "The hauling order is invalid." ]);
    if (objectp(vehicle) && mappingp(policy) &&
        stringp(policy["item"]) && sizeof(policy["item"]) &&
        intp(policy["max batch"]) && policy["max batch"] > 0 &&
        intp(policy["reserve floor"]) && policy["reserve floor"] >= 0 &&
        intp(policy["minimum sell price"]) &&
        policy["minimum sell price"] >= 0 &&
        intp(policy["allow partial fill"]) &&
        (policy["allow partial fill"] == 0 ||
            policy["allow partial fill"] == 1) &&
        policy["failure policy"] == "pause" &&
        function_exists("getCargoQuantity", vehicle))
    {
        int cargo = vehicle->getCargoQuantity(policy["item"]);
        int available = cargo - policy["reserve floor"];
        int quantity = available < policy["max batch"] ?
            available : policy["max batch"];
        if (quantity <= 0)
        {
            ret["failure"] = "The vehicle has no cargo above the reserve "
                "floor to dispatch.";
        }
        else
        {
            ret["failure"] = 0;
            ret["order"] = ([
                "order id": requestId,
                "item": policy["item"],
                "quantity": quantity,
                "max batch": policy["max batch"],
                "reserve floor": policy["reserve floor"],
                "minimum sell price": policy["minimum sell price"],
                "allow partial fill": policy["allow partial fill"],
                "failure policy": policy["failure policy"],
                "status": "in transit",
                "sold quantity": 0,
                "wait reason": ""
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int beginHaulingJourney(object user, string requestId,
    string origin, string destination, mapping routeInfo, int travelCost,
    object vehicle, mapping eventData, mapping policy)
{
    int ret = 0;
    mapping order = prepareHaulingOrder(vehicle, requestId, policy);
    mapping currentJourney = journeyForOwner(user);
    if (!stringp(order["failure"]) &&
        !(mappingp(currentJourney) &&
            currentJourney["request id"] == requestId))
    {
        ret = beginJourneyWithOrder(user, requestId, origin, destination,
            routeInfo, travelCost, vehicle, eventData, order["order"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validJourneyEventEffects(mapping eventData,
    int continues, int cashDelta, int vehicleDamage)
{
    int ret = 0;

    if (mappingp(eventData) && intp(continues) &&
        (continues == 0 || continues == 1) && intp(cashDelta) &&
        intp(vehicleDamage) && vehicleDamage >= 0)
    {
        if (member(({ "pirates", "bandits" }), eventData["type"]) >= 0)
        {
            ret = cashDelta < 0 && cashDelta > -2147483647 &&
                -cashDelta == eventData["bribe cost"] &&
                eventData["bribe cost"] > 0 && vehicleDamage == 0 &&
                continues == 1 &&
                pointerp(eventData["peaceful options"]) &&
                member(eventData["peaceful options"], "bribe") >= 0;
        }
        else if (eventData["type"] == "flotsam")
        {
            ret = intp(eventData["loot"]) && eventData["loot"] > 0 &&
                cashDelta == eventData["loot"] && vehicleDamage == 0 &&
                continues == 1;
        }
        else if (eventData["type"] == "storm")
        {
            ret = cashDelta == 0 && intp(eventData["damage"]) &&
                eventData["damage"] > 0 &&
                vehicleDamage == eventData["damage"];
        }
        else if (member(({ "merchant", "none" }), eventData["type"]) >= 0)
        {
            ret = cashDelta == 0 && vehicleDamage == 0 && continues == 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int recordJourneyEventResult(object user,
    string requestId, int continues, int cashDelta, int vehicleDamage)
{
    int ret = 0;
    mapping journey = journeyForOwner(user);
    mapping previousJourney = copyTravelValue(journey);
    mapping eventData = mappingp(journey["event data"]) ?
        journey["event data"] : ([]);
    int currentCash = objectp(user) &&
        function_exists("getTravelJourneyCash", user) ?
        user->getTravelJourneyCash() : -1;
    int currentStructure = -1;
    object vehicle = getJourneyVehicle(user, requestId);
    int validEffects = validJourneyEventEffects(eventData, continues,
        cashDelta, vehicleDamage);

    if (validEffects && cashDelta != 0)
    {
        validEffects = currentCash >= 0 &&
            (cashDelta < 0 ? currentCash >= -cashDelta :
                currentCash + cashDelta >= currentCash);
    }
    if (validEffects && vehicleDamage > 0)
    {
        validEffects = objectp(vehicle) &&
            function_exists("getCurrentStructure", vehicle) &&
            function_exists("takeDamage", vehicle) &&
            function_exists("set", vehicle);
        if (validEffects)
        {
            currentStructure = vehicle->getCurrentStructure();
            int expectedContinues = currentStructure > vehicleDamage;
            validEffects = continues == expectedContinues;
        }
    }

    if (stringp(requestId) && journey["request id"] == requestId &&
        journey["status"] == "encounter" &&
        intp(continues) && (continues == 0 || continues == 1) &&
        intp(cashDelta) && intp(vehicleDamage) && vehicleDamage >= 0 &&
        validEffects)
    {
        journey["status"] = "event resolved";
        journey["continues"] = continues;
        int saved = 1;
        if (cashDelta != 0)
        {
            saved = objectp(user) &&
                function_exists("setTravelJourneyCash", user) &&
                user->setTravelJourneyCash(currentCash + cashDelta);
        }
        if (saved && vehicleDamage > 0)
        {
            saved = vehicle->takeDamage(vehicleDamage) > 0;
        }
        if (saved)
        {
            saved = setJourneyForOwner(user, journey);
        }
        if (saved)
        {
            ret = persistJourneyOwner(user) ? 1 : -1;
        }
        if (ret != 1)
        {
            setJourneyForOwner(user, previousJourney);
            if (cashDelta != 0 && currentCash >= 0 &&
                function_exists("setTravelJourneyCash", user))
            {
                user->setTravelJourneyCash(currentCash);
            }
            if (vehicleDamage > 0 && objectp(vehicle) &&
                currentStructure >= 0)
            {
                vehicle->set("current structure", currentStructure);
            }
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
        validTravelEventForRoute(journey["route info"],
            journey["event data"]) &&
        member(({ "engage", "guard", "retreat", "surrender" }), order) >= 0 &&
        validTravelEncounterResult(result) &&
        result["order"] == order &&
        (!member(result, "round") || result["round"] == round) &&
        (!member(result, "enemy strength before") ||
            result["enemy strength before"] == enemyStrength);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validEncounterCargoResult(object user, object vehicle,
    string requestId, string order, mapping result)
{
    int ret = 1;
    string item = result["cargo item"];
    int lost = result["cargo lost"];

    if (sizeof(item))
    {
        int current = objectp(vehicle) ?
            vehicle->getCargoQuantity(item) : 0;
        int loss = current - result["cargo after"];
        mapping permitted =
            getPermittedTravelEncounterCargo(user, vehicle, requestId);
        ret = mappingp(permitted) && member(permitted, item) &&
            loss > 0 && loss <= permitted[item] &&
            (!member(result, "cargo lost") ||
                (intp(lost) && lost == loss));

        if (ret && order == "surrender")
        {
            mapping offer = getTravelEncounterSurrenderCargo(user,
                vehicle, requestId);
            ret = mappingp(offer) && sizeof(offer) &&
                item == offer["item"] && loss == 1 && intp(lost) &&
                lost == 1 && result["damage"] == 0 &&
                result["structure after"] ==
                    vehicle->getCurrentStructure() &&
                result["continues"] == 1 &&
                result["outcome"] == "surrendered";
        }
    }
    else
    {
        ret = !intp(lost) || lost == 0;
        if (ret && order == "surrender")
        {
            ret = 0;
        }
    }
    return ret;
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
    mapping previousJourney, string factionPath, int reputationDelta)
{
    int ret = 0;
    object factionModule = 0;
    mapping previousFactionState = ([]);
    int factionUpdated = 0;

    if (objectp(user) &&
        function_exists("snapshotFactionStateForTravel", user) &&
        function_exists("restoreFactionStateForTravel", user) &&
        function_exists("updateFactionDisposition", user))
    {
        factionModule = user;
    }
    else if (objectp(user) && function_exists("getModule", user))
    {
        factionModule = user->getModule("factions");
    }
    if (reputationDelta == 0)
    {
        ret = 1;
    }
    else if (objectp(factionModule) &&
        function_exists("snapshotFactionStateForTravel", factionModule) &&
        function_exists("restoreFactionStateForTravel", factionModule) &&
        function_exists("updateFactionDisposition", factionModule))
    {
        previousFactionState =
            factionModule->snapshotFactionStateForTravel(factionPath);
        if (mappingp(previousFactionState) &&
            sizeof(previousFactionState))
        {
            factionModule->updateFactionDisposition(factionPath,
                reputationDelta);
            factionUpdated = 1;
            ret = 1;
        }
    }

    if (ret)
    {
        ret = setJourneyForOwner(user, journey) &&
            function_exists("persistTravelEncounterState", user) ?
            user->persistTravelEncounterState() : 0;
        if (ret != 1)
        {
            setJourneyForOwner(user, previousJourney);
            if (factionUpdated)
            {
                factionModule->restoreFactionStateForTravel(factionPath,
                    previousFactionState);
            }
        }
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
    object vehicle = getJourneyVehicle(user, requestId);
    mapping eventData = mappingp(journey["event data"]) ?
        journey["event data"] : ([]);
    int reputationDelta = 0;
    string factionPath = "";

    if (validEncounterCommit(journey, requestId, eventType, order, result,
        round, enemyStrength) &&
        validEncounterCargoResult(user, vehicle, requestId, order, result))
    {
        mapping committedResult =
            committedEncounterResult(result, round, enemyStrength);
        string reputationOutcome =
            factionPatrolReputationOutcome(result);
        if (eventData["provider"] == "faction patrol" &&
            sizeof(reputationOutcome))
        {
            reputationDelta = factionPatrolReputationDelta(eventData,
                reputationOutcome);
        }
        if (reputationDelta != 0)
        {
            factionPath = eventData["faction path"];
            committedResult["faction reputation delta"] =
                reputationDelta;
        }
        journey["encounter round"] = round;
        journey["enemy strength"] = enemyStrength;
        journey["status"] = "event resolved";
        journey["continues"] = committedResult["continues"];
        journey["encounter order"] = order;
        journey["encounter result"] = committedResult;
        ret = saveEncounterCommit(user, journey, previousJourney,
            factionPath, reputationDelta);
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
private nomask string haulingOrderWaitReason(object user, object port,
    object vehicle, mapping order, int quantity)
{
    string ret = 0;
    if (!objectp(port) || !function_exists("isPort", port) ||
        !port->isPort() || !function_exists("hasLocalMarket", port) ||
        !port->hasLocalMarket())
    {
        ret = "Destination has no configured local market; cargo remains "
            "aboard.";
    }
    else if (!function_exists("supportsLocalMarketItem", port) ||
        !port->supportsLocalMarketItem(order["item"]))
    {
        ret = "Destination does not buy this item; cargo remains aboard.";
    }
    else if (!objectp(vehicle) ||
        vehicle->getCargoQuantity(order["item"]) <= 0)
    {
        ret = "No sale cargo remains on the selected vehicle.";
    }
    else if (quantity <= 0)
    {
        ret = "Destination cannot accept even one unit at the approved "
            "minimum price; cargo remains aboard.";
    }
    else
    {
        ret = "Destination market terms changed; cargo remains aboard.";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping bestHaulingSaleQuote(object port, string item,
    int maximumQuantity, int minimumPrice)
{
    mapping ret = ([]);
    int low = 1;
    int high = maximumQuantity;
    int best = 0;
    while (low <= high)
    {
        int middle = low + ((high - low) / 2);
        mapping preview = port->previewLocalMarketOrder(item, middle,
            "sell");
        if (mappingp(preview) && preview["valid"] &&
            preview["last unit price"] >= minimumPrice)
        {
            best = middle;
            low = middle + 1;
        }
        else
        {
            high = middle - 1;
        }
    }
    if (best > 0)
    {
        ret = port->quoteLocalMarketOrder(item, best, "sell");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int settleHaulingOrderAtArrival(object user, mapping journey,
    object vehicle)
{
    int ret = 1;
    mapping order = mappingp(journey["hauling order"]) ?
        journey["hauling order"] : ([]);
    if (sizeof(order) && order["status"] != "complete")
    {
        object trading = getService("trading");
        object port = objectp(trading) ?
            trading->getPort(journey["destination"]) : 0;
        int remaining = order["quantity"] - order["sold quantity"];
        int cargo = objectp(vehicle) ?
            vehicle->getCargoQuantity(order["item"]) : 0;
        int maximumQuantity = cargo < remaining ? cargo : remaining;
        mapping quote = ([]);

        if (order["status"] == "settling" &&
            stringp(order["quote id"]) && sizeof(order["quote id"]) &&
            intp(order["pending quantity"]) &&
            order["pending quantity"] > 0)
        {
            quote = ([ "id": order["quote id"],
                "quantity": order["pending quantity"] ]);
        }
        else if (maximumQuantity > 0 &&
            objectp(port) &&
            function_exists("previewLocalMarketOrder", port))
        {
            quote = bestHaulingSaleQuote(port, order["item"],
                maximumQuantity, order["minimum sell price"]);
        }
        if (sizeof(quote) && order["status"] != "settling" &&
            !order["allow partial fill"] &&
            quote["quantity"] != remaining)
        {
            quote = ([]);
        }

        if (!sizeof(quote))
        {
            string waitReason = haulingOrderWaitReason(user, port,
                vehicle, order, maximumQuantity);
            if (maximumQuantity > 0 && objectp(port) &&
                function_exists("previewLocalMarketOrder", port))
            {
                mapping fullOrder = port->previewLocalMarketOrder(
                    order["item"], maximumQuantity, "sell");
                mapping oneUnit = port->previewLocalMarketOrder(
                    order["item"], 1, "sell");
                if (mappingp(oneUnit) && oneUnit["valid"] &&
                    oneUnit["last unit price"] <
                        order["minimum sell price"])
                {
                    waitReason = "Current merchant price is below the "
                        "approved minimum; cargo remains aboard.";
                }
                else if (!mappingp(oneUnit) || !oneUnit["valid"])
                {
                    waitReason = "Destination has no capacity or merchant "
                        "funds for even one unit; cargo remains aboard.";
                }
                else if (!order["allow partial fill"] &&
                    (!mappingp(fullOrder) || !fullOrder["valid"]))
                {
                    waitReason = "Destination capacity or merchant funds "
                        "cannot cover the full shipment; no partial sale "
                        "was approved.";
                }
            }
            if (!order["allow partial fill"] &&
                maximumQuantity < remaining)
            {
                waitReason = "The complete remaining shipment is not "
                    "available; no partial sale was approved.";
            }
            order["status"] = "blocked";
            order["wait reason"] = waitReason;
        }
        else
        {
            if (order["status"] != "settling")
            {
                mapping previousJourney = copyTravelValue(journey);
                order["status"] = "settling";
                order["quote id"] = quote["id"];
                order["pending quantity"] = quote["quantity"];
                order["wait reason"] = "";
                journey["hauling order"] = order;
                setJourneyForOwner(user, journey);
                if (!persistJourneyOwner(user))
                {
                    setJourneyForOwner(user, previousJourney);
                    ret = 0;
                }
            }
            if (ret)
            {
                mapping allocation = ([ "hauling vehicle": ([
                    "object": vehicle,
                    "quantity": order["pending quantity"]
                ]) ]);
                int settled = objectp(trading) &&
                    function_exists("processLocalMarketOrder", trading) ?
                    trading->processLocalMarketOrder(user, port,
                        order["quote id"], allocation) : 0;
                if (settled)
                {
                    order["sold quantity"] += order["pending quantity"];
                    m_delete(order, "pending quantity");
                    order["status"] =
                        order["sold quantity"] == order["quantity"] ?
                            "complete" : "blocked";
                    if (order["status"] == "blocked")
                    {
                        order["wait reason"] = sprintf(
                            "Sold %d of %d approved units; the remaining "
                            "cargo stays aboard for a later retry.",
                            order["sold quantity"], order["quantity"]);
                    }
                    else
                    {
                        order["wait reason"] = "";
                    }
                }
                else
                {
                    mapping receipt = ([]);
                    mixed queryError = catch(receipt =
                        user->queryLocalMarketSettlement(
                            order["quote id"]); nolog);
                    if (!queryError && (!mappingp(receipt) ||
                        !member(receipt, "settled") ||
                        !receipt["settled"]))
                    {
                        order["status"] = "blocked";
                        order["wait reason"] = "The market quote is no "
                            "longer executable; cargo remains aboard for "
                            "a fresh quote.";
                        m_delete(order, "pending quantity");
                        m_delete(order, "quote id");
                    }
                    else
                    {
                        ret = 0;
                    }
                }
            }
        }
        journey["hauling order"] = order;
        setJourneyForOwner(user, journey);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistJourneyCompletion(object user, mapping journey,
    int arrived)
{
    int ret = 1;
    if (!arrived && mappingp(journey["hauling order"]))
    {
        journey["hauling order"]["status"] = "blocked";
        journey["hauling order"]["wait reason"] =
            "The journey failed before reaching the destination; any "
            "surviving cargo remains at the origin.";
    }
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
private nomask void notifyHaulingOrderCompleted(object user)
{
    mapping journey = journeyForOwner(user);
    mapping order = mappingp(journey) &&
        mappingp(journey["hauling order"]) ?
        journey["hauling order"] : ([]);

    if (objectp(user) && journey["status"] == "arrived" &&
        order["status"] == "complete")
    {
        catch(user->notifyCustomEvent("onHaulingOrderCompleted"); nolog);
    }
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
        if (applied == 1 && (!arrived ||
            settleHaulingOrderAtArrival(user, journeyForOwner(user),
                vehicle)))
        {
            ret = persistJourneyCompletion(user, journeyForOwner(user),
                arrived);
            if (ret > 0 && arrived)
            {
                notifyHaulingOrderCompleted(user);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int retryHaulingOrder(object user)
{
    int ret = 0;
    mapping journey = journeyForOwner(user);
    object vehicle = mappingp(journey) ?
        getJourneyVehicle(user, journey["request id"]) : 0;
    if (mappingp(journey) && journey["status"] == "arrived" &&
        mappingp(journey["hauling order"]) &&
        journey["hauling order"]["status"] == "blocked" &&
        objectp(user) &&
        user->getCurrentLocation() == journey["destination"] &&
        objectp(vehicle) &&
        vehicle->getLocation() == journey["destination"] &&
        settleHaulingOrderAtArrival(user, journey, vehicle))
    {
        ret = persistJourneyOwner(user);
        if (ret > 0)
        {
            notifyHaulingOrderCompleted(user);
        }
    }
    return ret;
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

#define MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_OWNER 8
#define MAX_HOLDING_FLEET_RECURRING_QUEUE_SIZE 16
#define MAX_HOLDING_FLEET_RECURRING_INTERVAL_DAYS 30

private int dispatchEncounterRollForTesting = -1;
private string dispatchEncounterTypeForTesting = "";
private mapping encounterRollOverridesForTesting = ([]);

/////////////////////////////////////////////////////////////////////////////
private nomask object registeredPort(string portName)
{
    object ret = 0;
    object trading = getService("trading");

    if (stringp(portName) && sizeof(portName) && objectp(trading))
    {
        foreach (object port in trading->getAvailablePorts())
        {
            if (objectp(port) && port->isPort() &&
                port->getPortName() == portName &&
                stringp(port->getPortAnchor()) &&
                sizeof(port->getPortAnchor()))
            {
                ret = port;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping dispatchEventData(object user, object vehicle,
    mapping route, string destination, string eventType,
    mapping cooldowns)
{
    mapping ret = ([]);
    object selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelEventSelector.c");

    if (objectp(selector) && objectp(vehicle) && mappingp(route))
    {
        selector->setVehicle(vehicle);
        selector->setEncounterUser(user);
        selector->setEncounterCooldowns(cooldowns);
        selector->setRouteInfo(route);
        selector->setDestination(destination);
        if (member(({ "pirates", "bandits", "storm", "merchant",
            "flotsam", "none", "faction patrol" }), eventType) >= 0)
        {
            selector->setEventTypeForTesting(eventType);
        }
        ret = selector->getJourneyEventData();
    }
    if (objectp(selector))
    {
        destruct(selector);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping dispatchVehicle(object user, string vehicleId)
{
    mapping ret = ([ "vehicle": 0, "origin": "" ]);

    if (objectp(user) && stringp(vehicleId) && sizeof(vehicleId) &&
        function_exists("getTraderVehicleById", user) &&
        function_exists("getPlayerHoldingLocations", user))
    {
        object vehicle = user->getTraderVehicleById(vehicleId);
        if (objectp(vehicle) && function_exists("getLocation", vehicle))
        {
            string origin = vehicle->getLocation();
            if (member(user->getPlayerHoldingLocations(), origin) > -1 &&
                objectp(registeredPort(origin)))
            {
                ret["vehicle"] = vehicle;
                ret["origin"] = origin;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolveHoldingFleetDispatchRoute(object user,
    string vehicleId, string destination)
{
    mapping ret = ([
        "success": 0,
        "reason": "No registered authored route is available.",
        "route": ([])
    ]);

    mapping dispatch = dispatchVehicle(user, vehicleId);
    object vehicle = dispatch["vehicle"];
    string origin = dispatch["origin"];

    if (objectp(vehicle) && sizeof(origin) &&
        objectp(registeredPort(destination)))
    {
        object source = registeredPort(origin);
        mapping routes = objectp(source) ? source->getTradeRoutes() : ([]);
        mapping route = mappingp(routes) ? routes[destination] : 0;

        if (mappingp(route) && stringp(route["type"]) &&
            intp(route["days"]) && route["days"] > 0 &&
            intp(route["danger"]) && route["danger"] >= 0 &&
            route["danger"] <= 100 &&
            route["destination anchor"] ==
                registeredPort(destination)->getPortAnchor())
        {
            mapping blueprint = getService("vehicle")->
                queryVehicleBlueprint(vehicle->query("vehicle type"));
            string fleetId = user->getTraderVehicleId(vehicle);
            int pendingJourney = getService("travel")->
                isVehicleOnPendingJourney(user, vehicle);

            if (!pendingJourney && stringp(fleetId) && sizeof(fleetId) &&
                mappingp(blueprint) &&
                blueprint["route type"] == route["type"] &&
                getService("vehicleManagement")->
                    isVehicleTypeAllowedAtLocation(user,
                        vehicle->query("vehicle type"), origin))
            {
                ret = ([
                    "success": 1,
                    "reason": "",
                    "route": ([
                        "vehicle id": fleetId,
                        "origin": origin,
                        "origin anchor": source->getPortAnchor(),
                        "destination": destination,
                        "destination anchor":
                            route["destination anchor"],
                        "type": route["type"],
                        "days": route["days"],
                        "danger": route["danger"]
                    ])
                ]);
            }
            else
            {
                ret["reason"] =
                    "The holding vehicle does not support this route.";
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyDispatchValue(mixed value)
{
    mixed ret = value;

    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyDispatchValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyDispatchValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int setEncounterForTesting(int dangerRoll, string eventType,
    mapping rollOverrides)
{
    int ret = 0;
    object caller = previous_object();
    if (objectp(caller) &&
        member(inherit_list(caller),
            "/lib/tests/framework/testFixture.c") >= 0 &&
        intp(dangerRoll) && dangerRoll >= 0 && dangerRoll < 100 &&
        member(({ "", "pirates", "bandits", "storm", "merchant",
            "flotsam", "none", "faction patrol" }), eventType) >= 0 &&
        mappingp(rollOverrides))
    {
        dispatchEncounterRollForTesting = dangerRoll;
        dispatchEncounterTypeForTesting = eventType;
        encounterRollOverridesForTesting = copyDispatchValue(rollOverrides);
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getRecurringDispatchEncounterForDueWork(
    object vehicle, mapping route, string destination, mapping cooldowns)
{
    int dangerRoll = dispatchEncounterRollForTesting >= 0 ?
        dispatchEncounterRollForTesting : random(100);
    string eventType = dispatchEncounterTypeForTesting;
    mapping ret = ([
        "roll": dangerRoll,
        "event data": dangerRoll < route["danger"] ?
            dispatchEventData(0, vehicle, route, destination, eventType,
                cooldowns) : ([])
    ]);

    dispatchEncounterRollForTesting = -1;
    dispatchEncounterTypeForTesting = "";
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping dispatchCompany(object user)
{
    mapping ret = ([]);
    if (objectp(user) &&
        function_exists("getTraderStateForPersistence", user))
    {
        mapping state = user->getTraderStateForPersistence();
        if (mappingp(state) && mappingp(state["company"]))
        {
            ret = state["company"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping dispatchRecords(object user)
{
    mapping ret = ([]);
    mapping company = dispatchCompany(user);
    if (mappingp(company))
    {
        if (!mappingp(company["holding fleet dispatches"]))
        {
            company["holding fleet dispatches"] = ([]);
        }
        ret = company["holding fleet dispatches"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping recurringDispatchOrders(object user)
{
    mapping ret = ([]);
    mapping company = dispatchCompany(user);
    if (mappingp(company))
    {
        if (!mappingp(company["holding fleet recurring orders"]))
        {
            company["holding fleet recurring orders"] = ([]);
        }
        ret = company["holding fleet recurring orders"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int canonicalDispatchId(string requestId)
{
    int ret = stringp(requestId) && sizeof(requestId) <= 64 &&
        sizeof(regexp(({ requestId }),
            "^holding-dispatch-[0-9]+-[0-9]+$"));
    int timestamp;
    int nonce;
    if (ret)
    {
        ret = sscanf(requestId, "holding-dispatch-%d-%d",
            timestamp, nonce) == 2 &&
            requestId == sprintf("holding-dispatch-%d-%d",
                timestamp, nonce);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int canonicalRecurringDispatchId(string orderId)
{
    int ret = stringp(orderId) && sizeof(orderId) <= 64 &&
        sizeof(regexp(({ orderId }),
            "^holding-recurring-[0-9]+-[0-9]+$"));
    int timestamp;
    int nonce;
    if (ret)
    {
        ret = sscanf(orderId, "holding-recurring-%d-%d",
            timestamp, nonce) == 2 &&
            orderId == sprintf("holding-recurring-%d-%d",
                timestamp, nonce);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recurringOrderLocksVehicle(mapping order,
    string vehicleId)
{
    int ret = mappingp(order) && order["status"] != "stopped" &&
        order["launching vehicle"] != vehicleId &&
        pointerp(order["vehicle queue"]) &&
        intp(order["next index"]) &&
        order["next index"] < sizeof(order["vehicle queue"]);
    if (ret)
    {
        for (int index = order["next index"];
            index < sizeof(order["vehicle queue"]); index++)
        {
            if (order["vehicle queue"][index] == vehicleId)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validRecurringDispatchOrder(mapping order)
{
    int ret = mappingp(order) && order["version"] == 1 &&
        canonicalRecurringDispatchId(order["order id"]) &&
        member(({ "active", "paused", "stopped" }),
            order["status"]) >= 0 &&
        stringp(order["origin"]) && sizeof(order["origin"]) &&
        stringp(order["destination"]) && sizeof(order["destination"]) &&
        intp(order["interval days"]) && order["interval days"] > 0 &&
        order["interval days"] <=
            MAX_HOLDING_FLEET_RECURRING_INTERVAL_DAYS &&
        intp(order["interval minutes"]) &&
        order["interval minutes"] == order["interval days"] * 1440 &&
        intp(order["next dispatch minute"]) &&
        stringp(order["active run"]) &&
        intp(order["next index"]) && order["next index"] >= 0 &&
        pointerp(order["vehicle queue"]) &&
        sizeof(order["vehicle queue"]) >= 2 &&
        sizeof(order["vehicle queue"]) <=
            MAX_HOLDING_FLEET_RECURRING_QUEUE_SIZE &&
        pointerp(order["run request ids"]) &&
        sizeof(order["run request ids"]) ==
            sizeof(order["vehicle queue"]) &&
        mappingp(order["routes"]) &&
        mappingp(order["cargo snapshots"]) &&
        order["next index"] < sizeof(order["vehicle queue"]);

    if (ret)
    {
        foreach (string vehicleId in order["vehicle queue"])
        {
            ret = ret && stringp(vehicleId) && sizeof(vehicleId) &&
                mappingp(order["routes"][vehicleId]) &&
                mappingp(order["cargo snapshots"][vehicleId]) &&
                sizeof(order["cargo snapshots"][vehicleId]);
        }
        foreach (string requestId in order["run request ids"])
        {
            ret = ret && canonicalDispatchId(requestId);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int crewIsBasedAtHolding(object user, object vehicle,
    string holding);
private nomask int vehicleAssignedToTradeRun(object user, object vehicle);
private nomask int persistDispatchOwner(object user);
private nomask int destinationWarehouseAvailable(object user,
    string destination);
private nomask int destinationWarehouseCanAccept(object user,
    string destination, mapping cargo);
private nomask int cargoMappingsMatch(mapping expected, mapping actual);
public nomask mapping getAvailableHoldingFleetDispatchRoutes(object user,
    string vehicleId);
public nomask mapping startHoldingFleetDispatch(object user,
    string requestId, string vehicleId, string destination);

/////////////////////////////////////////////////////////////////////////////
public nomask mapping createHoldingFleetRecurringOrder(object user,
    string orderId, string destination, int intervalDays,
    string *vehicleQueue)
{
    mapping ret = ([ "success": 0, "reason": "The recurring order is "
        "invalid." ]);
    mapping orders = recurringDispatchOrders(user);
    mapping routesByVehicle = ([]);
    mapping cargoByVehicle = ([]);
    mapping seenVehicles = ([]);
    string origin = "";
    object calendar = getService("environment");
    int departureMinute = objectp(calendar) ?
        calendar->worldMinute() : -1;
    int available = canonicalRecurringDispatchId(orderId) &&
        !member(orders, orderId) && pointerp(vehicleQueue) &&
        sizeof(vehicleQueue) >= 2 &&
        sizeof(vehicleQueue) <=
            MAX_HOLDING_FLEET_RECURRING_QUEUE_SIZE &&
        intp(intervalDays) && intervalDays > 0 &&
        intervalDays <= MAX_HOLDING_FLEET_RECURRING_INTERVAL_DAYS &&
        destinationWarehouseAvailable(user, destination) &&
        departureMinute >= 0;
    mapping previousOrders = copyDispatchValue(orders);
    int activeOrderCount = 0;

    foreach (string existingId, mapping existingOrder in orders)
    {
        if (mappingp(existingOrder) &&
            member(({ "active", "paused" }), existingOrder["status"]) >= 0)
        {
            activeOrderCount++;
        }
    }

    if (available)
    {
        foreach (string vehicleId in vehicleQueue)
        {
            mapping candidate = dispatchVehicle(user, vehicleId);
            object vehicle = candidate["vehicle"];
            string vehicleOrigin = candidate["origin"];
            mapping routeResult = objectp(vehicle) ?
                resolveHoldingFleetDispatchRoute(user, vehicleId,
                    destination) : ([]);
            mapping route = mappingp(routeResult) &&
                routeResult["success"] ? routeResult["route"] : 0;
            string home = objectp(vehicle) ?
                vehicle->query("home location") : 0;
            mapping pendingConstruction = objectp(vehicle) ?
                vehicle->query("pending construction") : ([]);
            int reconnectRequired = objectp(user) &&
                function_exists("personalWarehouseTransferNeedsReconnect",
                    user) && user->personalWarehouseTransferNeedsReconnect();

            if (!objectp(vehicle) || !mappingp(route) ||
                member(seenVehicles, vehicleId) ||
                (sizeof(origin) && origin != vehicleOrigin) ||
                user->getCurrentLocation() != vehicleOrigin ||
                (stringp(home) && sizeof(home) && home != vehicleOrigin) ||
                !crewIsBasedAtHolding(user, vehicle, vehicleOrigin) ||
                vehicleAssignedToTradeRun(user, vehicle) ||
                reconnectRequired ||
                (mappingp(pendingConstruction) &&
                    sizeof(pendingConstruction)))
            {
                available = 0;
            }
            else
            {
                seenVehicles[vehicleId] = 1;
                origin = vehicleOrigin;
                routesByVehicle[vehicleId] = copyDispatchValue(route);
                cargoByVehicle[vehicleId] =
                    copyDispatchValue(vehicle->getCargo());
            }
        }
    }

    if (!available)
    {
        ret["reason"] = "Select at least two eligible, loaded vehicles "
            "based at the same holding and a leased destination.";
    }
    else if (activeOrderCount >=
        MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_OWNER)
    {
        ret["reason"] = "The owner already has the maximum number of "
            "recurring shipment orders.";
    }
    else
    {
        string *stoppedIds = filter(m_indices(orders),
            (: mappingp($2[$1]) && $2[$1]["status"] == "stopped" :),
            orders);
        stoppedIds = sort_array(stoppedIds, (: $1 < $2 :));
        while (sizeof(orders) >=
            MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_OWNER &&
            sizeof(stoppedIds))
        {
            m_delete(orders, stoppedIds[0]);
            stoppedIds = stoppedIds[1..];
        }
        if (sizeof(orders) >=
            MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_OWNER)
        {
            ret["reason"] = "The owner already has the maximum number of "
                "recurring shipment orders.";
        }
        else
        {
            mixed *requestIds = ({});
            mapping records = dispatchRecords(user);
            for (int index = 0; index < sizeof(vehicleQueue); index++)
            {
                string requestId = sprintf("holding-dispatch-%d-%d",
                    time(), random(1000000000));
                while (member(records, requestId) ||
                    member(requestIds, requestId) >= 0)
                {
                    requestId = sprintf("holding-dispatch-%d-%d",
                        time(), random(1000000000));
                }
                requestIds += ({ requestId });
            }

            mapping order = ([
                "version": 1,
                "order id": orderId,
                "status": "active",
                "origin": origin,
                "destination": destination,
                "interval days": intervalDays,
                "interval minutes": intervalDays * 1440,
                "next dispatch minute": departureMinute +
                    intervalDays * 1440,
                "next index": 0,
                "active run": "",
                "vehicle queue": vehicleQueue + ({}),
                "run request ids": requestIds,
                "routes": routesByVehicle,
                "cargo snapshots": cargoByVehicle,
                "notice sent": 0,
                "notice reason": ""
            ]);
            orders[orderId] = order;
            if (persistDispatchOwner(user))
            {
                ret = ([ "success": 1, "reason": "",
                    "order": copyDispatchValue(order) ]);
            }
            else
            {
                orders = recurringDispatchOrders(user);
                foreach (string id in m_indices(orders))
                {
                    m_delete(orders, id);
                }
                foreach (string id, mapping existing in previousOrders)
                {
                    orders[id] = existing;
                }
                ret["reason"] = "The recurring order could not be saved.";
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getOwnerHoldingFleetRecurringOrders(object user)
{
    return copyDispatchValue(recurringDispatchOrders(user));
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping processDueHoldingFleetRecurringOrders(object user,
    int worldMinute)
{
    mapping ret = ([ "success": 1, "processed": 0, "error": "" ]);
    mapping orders = recurringDispatchOrders(user);
    string *orderIds = sort_array(m_indices(orders),
        (: $1 < $2 :));
    int processed = 0;

    foreach (string orderId in orderIds)
    {
        mapping order = orders[orderId];
        if (processed < MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_OWNER &&
            mappingp(order) && order["status"] == "active" &&
            !validRecurringDispatchOrder(order))
        {
            mapping previous = copyDispatchValue(order);
            order["status"] = "paused";
            order["notice sent"] = 0;
            order["notice reason"] =
                "The saved recurring order is invalid and needs review.";
            order["paused at"] = time();
            orders[orderId] = order;
            if (!persistDispatchOwner(user))
            {
                orders[orderId] = previous;
                ret["success"] = 0;
                ret["error"] = "The invalid recurring order pause could "
                    "not be saved.";
            }
            processed++;
        }
        else if (processed < MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_OWNER &&
            mappingp(order) && order["status"] == "active" &&
            (!stringp(order["active run"]) ||
                !sizeof(order["active run"])) &&
            intp(order["next dispatch minute"]) &&
            worldMinute >= order["next dispatch minute"])
        {
            int index = order["next index"];
            if (pointerp(order["vehicle queue"]) && intp(index) &&
                index >= 0 && index < sizeof(order["vehicle queue"]))
            {
                string vehicleId = order["vehicle queue"][index];
                string requestId = order["run request ids"][index];
                mapping candidate = dispatchVehicle(user, vehicleId);
                object vehicle = candidate["vehicle"];
                mapping routeResult = objectp(vehicle) ?
                    resolveHoldingFleetDispatchRoute(user, vehicleId,
                        order["destination"]) : ([]);
                mapping route = mappingp(routeResult) &&
                    routeResult["success"] ? routeResult["route"] : 0;
                mapping savedRoute = order["routes"][vehicleId];
                mapping cargo =
                    mappingp(order["cargo snapshots"]) ?
                    order["cargo snapshots"][vehicleId] : ([]);
                int eligible = objectp(vehicle) &&
                    candidate["origin"] == order["origin"] &&
                    user->getCurrentLocation() == order["origin"] &&
                    mappingp(route) &&
                    mappingp(savedRoute) &&
                    route["vehicle id"] == savedRoute["vehicle id"] &&
                    route["origin"] == savedRoute["origin"] &&
                    route["destination"] == savedRoute["destination"] &&
                    route["origin anchor"] ==
                        savedRoute["origin anchor"] &&
                    route["type"] == savedRoute["type"] &&
                    route["days"] == savedRoute["days"] &&
                    route["danger"] == savedRoute["danger"] &&
                    route["destination anchor"] ==
                        savedRoute["destination anchor"] &&
                    cargoMappingsMatch(cargo, vehicle->getCargo()) &&
                    destinationWarehouseAvailable(user,
                        order["destination"]) &&
                    destinationWarehouseCanAccept(user,
                        order["destination"], cargo);

                if (!eligible)
                {
                    mapping previous = copyDispatchValue(order);
                    order["status"] = "paused";
                    order["notice sent"] = 0;
                    order["notice reason"] =
                        "The next queued vehicle, route, or destination "
                        "is blocked.";
                    order["paused at"] = time();
                    orders[orderId] = order;
                    if (!persistDispatchOwner(user))
                    {
                        orders[orderId] = previous;
                        ret["success"] = 0;
                        ret["error"] = "The recurring order pause could "
                            "not be saved.";
                    }
                    processed++;
                }
                else
                {
                    order["launching vehicle"] = vehicleId;
                    orders[orderId] = order;
                    mapping started = startHoldingFleetDispatch(user,
                        requestId, vehicleId, order["destination"]);
                    m_delete(order, "launching vehicle");
                    if (started["success"])
                    {
                        mapping previous = copyDispatchValue(order);
                        order["active run"] = requestId;
                        order["next dispatch minute"] =
                            worldMinute + order["interval minutes"];
                        if (started["dispatch"]["status"] == "encounter")
                        {
                            order["status"] = "paused";
                            order["notice sent"] = 0;
                            order["notice reason"] =
                                "A shipment encounter needs owner "
                                "resolution.";
                            order["paused at"] = time();
                        }
                        orders[orderId] = order;
                        if (!persistDispatchOwner(user))
                        {
                            orders[orderId] = previous;
                            ret["success"] = 0;
                            ret["error"] = "The recurring run could not "
                                "be linked to its order.";
                        }
                    }
                    else
                    {
                        mapping previous = copyDispatchValue(order);
                        order["status"] = "paused";
                        order["notice sent"] = 0;
                        order["notice reason"] = started["reason"];
                        order["paused at"] = time();
                        orders[orderId] = order;
                        if (!persistDispatchOwner(user))
                        {
                            orders[orderId] = previous;
                            ret["success"] = 0;
                            ret["error"] = "The blocked recurring order "
                                "could not be saved.";
                        }
                    }
                    processed++;
                }
                if (objectp(vehicle))
                {
                    destruct(vehicle);
                }
            }
            else
            {
                mapping previous = copyDispatchValue(order);
                order["status"] = "stopped";
                order["stopped at"] = time();
                orders[orderId] = order;
                if (!persistDispatchOwner(user))
                {
                    orders[orderId] = previous;
                    ret["success"] = 0;
                    ret["error"] = "The exhausted order could not be saved.";
                }
                processed++;
            }
        }
        else if (processed <
            MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_OWNER &&
            mappingp(order) && order["status"] == "active" &&
            stringp(order["active run"]) && sizeof(order["active run"]))
        {
            mapping dispatch = dispatchRecords(user)[order["active run"]];
            string pauseReason = "";
            if (!mappingp(dispatch))
            {
                pauseReason = "The active dispatch receipt is unavailable.";
            }
            else if (dispatch["status"] == "encounter")
            {
                pauseReason = "A shipment encounter needs owner resolution.";
            }
            else if (dispatch["status"] == "failed")
            {
                pauseReason = "The active shipment failed and needs owner "
                    "review.";
            }
            else if (dispatch["status"] == "arrived" &&
                !destinationWarehouseCanAccept(user,
                    order["destination"], dispatch["cargo"]))
            {
                pauseReason = "The destination warehouse lease or "
                    "capacity is blocked.";
            }
            if (sizeof(pauseReason))
            {
                mapping previous = copyDispatchValue(order);
                order["status"] = "paused";
                order["notice sent"] = 0;
                order["notice reason"] = pauseReason;
                order["paused at"] = time();
                orders[orderId] = order;
                if (!persistDispatchOwner(user))
                {
                    orders[orderId] = previous;
                    ret["success"] = 0;
                    ret["error"] = "The blocked recurring order could "
                        "not be saved.";
                }
                processed++;
            }
        }
    }
    ret["processed"] = processed;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int markHoldingFleetRecurringNoticeSent(object user,
    string orderId)
{
    int ret = 0;
    mapping orders = recurringDispatchOrders(user);
    mapping order = orders[orderId];
    if (mappingp(order) && order["status"] == "paused" &&
        !order["notice sent"])
    {
        mapping previous = copyDispatchValue(order);
        order["notice sent"] = 1;
        orders[orderId] = order;
        if (persistDispatchOwner(user))
        {
            ret = 1;
        }
        else
        {
            orders[orderId] = previous;
            ret = -1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping stopHoldingFleetRecurringOrder(object user,
    string orderId)
{
    mapping ret = ([ "success": 0, "reason": "The recurring order is "
        "unavailable." ]);
    mapping orders = recurringDispatchOrders(user);
    mapping order = orders[orderId];
    if (mappingp(order) && order["status"] != "stopped")
    {
        mapping previous = copyDispatchValue(order);
        order["status"] = "stopped";
        order["stopped at"] = time();
        orders[orderId] = order;
        if (persistDispatchOwner(user))
        {
            ret = ([ "success": 1, "reason": "",
                "order": copyDispatchValue(order) ]);
        }
        else
        {
            orders[orderId] = previous;
            ret["reason"] = "The order stop could not be saved.";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resumeHoldingFleetRecurringOrder(object user,
    string orderId)
{
    mapping ret = ([ "success": 0, "reason": "The recurring order cannot "
        "be resumed." ]);
    mapping orders = recurringDispatchOrders(user);
    mapping order = orders[orderId];

    if (mappingp(order) && order["status"] == "paused" &&
        validRecurringDispatchOrder(order))
    {
        mapping previous = copyDispatchValue(order);
        mapping records = dispatchRecords(user);
        int ready = 1;
        if (sizeof(order["active run"]))
        {
            mapping dispatch = records[order["active run"]];
            int index = order["next index"];
            if (mappingp(dispatch) && dispatch["status"] == "delivered" &&
                dispatch["delivery receipt"] ==
                    "holding-dispatch-delivery:" +
                        order["active run"] &&
                index < sizeof(order["vehicle queue"]) &&
                order["vehicle queue"][index] == dispatch["vehicle id"])
            {
                order["next index"]++;
                order["active run"] = "";
            }
            else
            {
                ready = 0;
                ret["reason"] = "Resolve and claim the active dispatch "
                    "before resuming its queue.";
            }
        }

        if (ready && order["next index"] >=
            sizeof(order["vehicle queue"]))
        {
            order["status"] = "stopped";
            order["stopped at"] = time();
        }
        else if (ready)
        {
            string vehicleId =
                order["vehicle queue"][order["next index"]];
            mapping candidate = dispatchVehicle(user, vehicleId);
            object vehicle = candidate["vehicle"];
            mapping routeResult = objectp(vehicle) ?
                resolveHoldingFleetDispatchRoute(user, vehicleId,
                    order["destination"]) : ([]);
            mapping route = mappingp(routeResult) &&
                routeResult["success"] ? routeResult["route"] : 0;
            mapping savedRoute = order["routes"][vehicleId];
            mapping cargo = order["cargo snapshots"][vehicleId];
            mapping pendingConstruction = objectp(vehicle) ?
                vehicle->query("pending construction") : ([]);
            string home = objectp(vehicle) ?
                vehicle->query("home location") : 0;
            int reconnectRequired = objectp(user) &&
                function_exists("personalWarehouseTransferNeedsReconnect",
                    user) && user->personalWarehouseTransferNeedsReconnect();
            int eligible = objectp(vehicle) &&
                candidate["origin"] == order["origin"] &&
                user->getCurrentLocation() == order["origin"] &&
                mappingp(route) && mappingp(savedRoute) &&
                route["vehicle id"] == savedRoute["vehicle id"] &&
                route["origin"] == savedRoute["origin"] &&
                route["destination"] == savedRoute["destination"] &&
                route["origin anchor"] == savedRoute["origin anchor"] &&
                route["destination anchor"] ==
                    savedRoute["destination anchor"] &&
                route["type"] == savedRoute["type"] &&
                route["days"] == savedRoute["days"] &&
                route["danger"] == savedRoute["danger"] &&
                cargoMappingsMatch(cargo, vehicle->getCargo()) &&
                destinationWarehouseAvailable(user,
                    order["destination"]) &&
                destinationWarehouseCanAccept(user,
                    order["destination"], cargo) &&
                (!stringp(home) || !sizeof(home) ||
                    home == order["origin"]) &&
                crewIsBasedAtHolding(user, vehicle, order["origin"]) &&
                !vehicleAssignedToTradeRun(user, vehicle) &&
                !reconnectRequired &&
                (!mappingp(pendingConstruction) ||
                    !sizeof(pendingConstruction));
            if (eligible)
            {
                order["status"] = "active";
                order["notice sent"] = 0;
                order["notice reason"] = "";
            }
            else
            {
                ready = 0;
                ret["reason"] = "The next queued vehicle, route, or "
                    "destination is still blocked.";
            }
            if (objectp(vehicle))
            {
                destruct(vehicle);
            }
        }

        if (ready)
        {
            orders[orderId] = order;
            if (persistDispatchOwner(user))
            {
                ret = ([ "success": 1, "reason": "",
                    "order": copyDispatchValue(order) ]);
            }
            else
            {
                orders[orderId] = previous;
                ret["reason"] = "The recurring order could not be saved.";
            }
        }
        else
        {
            orders[orderId] = previous;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int dispatchIsActive(mapping record)
{
    return mappingp(record) &&
        member(({ "in transit", "encounter", "arrived" }),
            record["status"]) >= 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isVehicleLockedForDispatch(object user, object vehicle)
{
    int ret = 0;
    if (objectp(user) && objectp(vehicle) &&
        function_exists("getTraderVehicleId", user))
    {
        string vehicleId = user->getTraderVehicleId(vehicle);
        mapping records = dispatchRecords(user);
        foreach (string requestId, mapping record in records)
        {
            if (dispatchIsActive(record) &&
                record["vehicle id"] == vehicleId)
            {
                ret = 1;
            }
        }
        mapping orders = recurringDispatchOrders(user);
        foreach (string orderId, mapping order in orders)
        {
            if (recurringOrderLocksVehicle(order, vehicleId))
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validDispatchCargo(object user, mapping cargo)
{
    int ret = mappingp(cargo) && sizeof(cargo);
    object warehouse = getService("warehouse");

    if (ret && objectp(warehouse))
    {
        foreach (mixed item, mixed quantity in cargo)
        {
            if (!stringp(item) || !sizeof(item) || !intp(quantity) ||
                quantity <= 0 ||
                !warehouse->isRegisteredWarehouseCommodity(user, item))
            {
                ret = 0;
            }
        }
    }
    else
    {
        ret = 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int crewIsBasedAtHolding(object user, object vehicle,
    string holding)
{
    int ret = objectp(user) && objectp(vehicle);
    mapping crew = ret ? vehicle->getCrew() : ([]);

    if (ret && mappingp(crew))
    {
        foreach (string slot, mixed rosterId in crew)
        {
            if (stringp(rosterId) && sizeof(rosterId))
            {
                object worker = user->getHenchmanById(rosterId);
                mapping assignment = objectp(worker) ?
                    worker->dutyAssignment() : ([]);
                if (!objectp(worker) || worker->location() != holding ||
                    worker->activity() != "vehicle crew" ||
                    !mappingp(assignment) ||
                    assignment["duty"] != "vehicle crew" ||
                    assignment["reference"] !=
                        "vehicle crew:" + rosterId)
                {
                    ret = 0;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int vehicleAssignedToTradeRun(object user, object vehicle)
{
    int ret = 0;
    mapping state = objectp(user) &&
        function_exists("getTraderStateForPersistence", user) ?
        user->getTraderStateForPersistence() : ([]);
    mapping assignments = mappingp(state) &&
        mappingp(state["trade runs"]) ? state["trade runs"] : ([]);

    foreach (string runId, object assignedVehicle in assignments)
    {
        if (assignedVehicle == vehicle)
        {
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistDispatchOwner(object user)
{
    int ret = 0;
    if (objectp(user) && function_exists("persistPlayerState", user))
    {
        mixed failure = catch(ret = user->persistPlayerState(({})); nolog);
        if (failure)
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int destinationWarehouseAvailable(object user,
    string destination)
{
    int ret = 0;
    object warehouse = getService("warehouse");
    if (objectp(user) && objectp(warehouse) &&
        warehouse->hasWarehouseAtLocation(user, destination))
    {
        mapping lease = warehouse->getWarehouseLeaseStatus(user,
            destination);
        ret = mappingp(lease) && lease["active"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int destinationWarehouseCanAccept(object user,
    string destination, mapping cargo)
{
    int ret = 0;
    mapping warehouse = objectp(user) &&
        function_exists("getWarehouseState", user) ?
        user->getWarehouseState(destination) : ([]);
    if (mappingp(warehouse) && intp(warehouse["capacity"]) &&
        mappingp(warehouse["inventory"]) && mappingp(cargo))
    {
        int used = 0;
        int incoming = 0;
        foreach (string item, int quantity in warehouse["inventory"])
        {
            if (quantity > 0)
            {
                used += quantity;
            }
        }
        foreach (string item, int quantity in cargo)
        {
            if (quantity > 0)
            {
                incoming += quantity;
            }
        }
        ret = used + incoming <= warehouse["capacity"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int dispatchRequestMatches(mapping record,
    string vehicleId, string destination)
{
    return mappingp(record) && record["vehicle id"] == vehicleId &&
        record["destination"] == destination;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping pruneDispatchRecords(mapping records)
{
    mapping ret = copyDispatchValue(records);
    string *terminal = filter(m_indices(ret),
        (: mappingp($2[$1]) &&
            member(({ "delivered", "failed" }), $2[$1]["status"]) >= 0 :),
        ret);

    terminal = sort_array(terminal, (: $1 < $2 :));
    while (sizeof(ret) >= 64 && sizeof(terminal))
    {
        m_delete(ret, terminal[0]);
        terminal = terminal[1..];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getAvailableHoldingFleetDispatchRoutes(object user,
    string vehicleId)
{
    mapping ret = ([]);
    mapping candidate = dispatchVehicle(user, vehicleId);
    object vehicle = candidate["vehicle"];
    string origin = candidate["origin"];
    object source = sizeof(origin) ? registeredPort(origin) : 0;
    mapping routes = objectp(source) ? source->getTradeRoutes() : ([]);

    if (objectp(vehicle) && mappingp(routes) &&
        sizeof(vehicle->getCargo()) &&
        validDispatchCargo(user, vehicle->getCargo()) &&
        !isVehicleLockedForDispatch(user, vehicle) &&
        !getService("travel")->isVehicleOnPendingJourney(user, vehicle))
    {
        foreach (string destination in m_indices(routes))
        {
            mapping result = resolveHoldingFleetDispatchRoute(user,
                vehicleId, destination);
            if (result["success"] &&
                destinationWarehouseAvailable(user, destination))
            {
                ret[destination] = result["route"];
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping startHoldingFleetDispatch(object user,
    string requestId, string vehicleId, string destination)
{
    mapping ret = ([ "success": 0, "reason": "The dispatch is invalid." ]);
    mapping records = dispatchRecords(user);
    mapping previousRecords = copyDispatchValue(records);
    mapping existing = records[requestId];

    if (canonicalDispatchId(requestId) &&
        dispatchRequestMatches(existing, vehicleId, destination))
    {
        ret = ([
            "success": 1,
            "reason": "",
            "dispatch": copyDispatchValue(existing)
        ]);
    }
    else if (canonicalDispatchId(requestId) &&
        !member(records, requestId))
    {
        mapping routeResult = resolveHoldingFleetDispatchRoute(user,
            vehicleId, destination);
        mapping candidate = dispatchVehicle(user, vehicleId);
        object vehicle = candidate["vehicle"];
        string origin = candidate["origin"];
        mapping cargo = objectp(vehicle) ? vehicle->getCargo() : ([]);
        string home = objectp(vehicle) ? vehicle->query("home location") : 0;
        object calendar = getService("environment");
        int departureMinute = objectp(calendar) ?
            calendar->worldMinute() : -1;
        int reconnectRequired = objectp(user) &&
            function_exists("personalWarehouseTransferNeedsReconnect", user)
            && user->personalWarehouseTransferNeedsReconnect();
        mapping pendingConstruction = objectp(vehicle) ?
            vehicle->query("pending construction") : ([]);

        if (!routeResult["success"])
        {
            ret["reason"] = routeResult["reason"];
        }
        else if (!objectp(vehicle) || !destinationWarehouseAvailable(user,
            destination) || !validDispatchCargo(user, cargo))
        {
            ret["reason"] = "The vehicle needs eligible cargo and an active "
                "destination warehouse.";
        }
        else if (reconnectRequired)
        {
            ret["reason"] = "Reconnect before starting another dispatch.";
        }
        else if (departureMinute < 0 ||
            !function_exists("getCurrentLocation", user) ||
            user->getCurrentLocation() != origin ||
            (stringp(home) && sizeof(home) && home != origin) ||
            !crewIsBasedAtHolding(user, vehicle, origin) ||
            vehicleAssignedToTradeRun(user, vehicle) ||
            (mappingp(pendingConstruction) &&
                sizeof(pendingConstruction)) ||
            isVehicleLockedForDispatch(user, vehicle))
        {
            ret["reason"] = "The vehicle or its holding-based crew is not "
                "available for dispatch.";
        }
        else if (sizeof(records) >= 64 &&
            sizeof(pruneDispatchRecords(records)) >= 64)
        {
            ret["reason"] = "Complete or clear an older dispatch before "
                "starting another.";
        }
        else
        {
            mapping company = dispatchCompany(user);
            mapping nextRecords = pruneDispatchRecords(records);
            mapping route = routeResult["route"];
            mapping previousCooldowns =
                function_exists("getTravelEncounterCooldowns", user) ?
                user->getTravelEncounterCooldowns() : ([]);
            int dangerRoll = dispatchEncounterRollForTesting >= 0 ?
                dispatchEncounterRollForTesting : random(100);
            string eventType = dispatchEncounterTypeForTesting;
            int encounterTriggered = dangerRoll < route["danger"];
            mapping eventData = encounterTriggered ?
                dispatchEventData(user, vehicle, route, destination,
                    eventType, 0) :
                ([]);
            dispatchEncounterRollForTesting = -1;
            dispatchEncounterTypeForTesting = "";
            mapping record = ([
                "version": 1,
                "request id": requestId,
                "status": encounterTriggered ? "encounter" : "in transit",
                "vehicle id": vehicleId,
                "origin": origin,
                "destination": destination,
                "route": copyDispatchValue(route),
                "cargo": copyDispatchValue(cargo),
                "departure minute": departureMinute,
                "arrival minute": departureMinute + route["days"] * 1440,
                "departure receipt": "holding-dispatch-departed:" +
                    requestId
            ]);
            if (encounterTriggered)
            {
                record["event data"] = eventData;
                if (member(({ "pirates", "bandits" }),
                    eventData["type"]) >= 0)
                {
                    record["encounter round"] = 1;
                    record["enemy strength"] =
                        3 + route["danger"] / 40;
                    record["encounter rounds"] = ({});
                }
            }

            if (!stringp(home) || !sizeof(home))
            {
                vehicle->set("home location", origin);
            }
            nextRecords[requestId] = record;
            company["holding fleet dispatches"] = nextRecords;
            mapping nextCooldowns = getService("travel")->
                updatedTravelEncounterCooldowns(previousCooldowns,
                    eventData, departureMinute);
            int cooldownSaved =
                !function_exists("setTravelEncounterCooldowns", user) ||
                user->setTravelEncounterCooldowns(nextCooldowns);
            if (cooldownSaved && persistDispatchOwner(user))
            {
                ret = ([
                    "success": 1,
                    "reason": "",
                    "dispatch": copyDispatchValue(record)
                ]);
            }
            else
            {
                company["holding fleet dispatches"] = previousRecords;
                vehicle->set("home location", home);
                if (function_exists("setTravelEncounterCooldowns", user))
                {
                    user->setTravelEncounterCooldowns(previousCooldowns);
                }
                ret["reason"] = "The dispatch could not be saved.";
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int cargoMappingsMatch(mapping expected, mapping actual)
{
    int ret = mappingp(expected) && mappingp(actual) &&
        sizeof(expected) == sizeof(actual);
    if (ret)
    {
        foreach (mixed item, mixed quantity in expected)
        {
            if (!member(actual, item) || actual[item] != quantity)
            {
                ret = 0;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
/////////////////////////////////////////////////////////////////////////////
private nomask mapping dispatchCombatRound(mapping dispatch, int round)
{
    mapping ret = ([]);
    if (mappingp(dispatch) && pointerp(dispatch["encounter rounds"]))
    {
        foreach (mapping result in dispatch["encounter rounds"])
        {
            if (mappingp(result) && result["round"] == round)
            {
                ret = result;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolveHoldingFleetDispatchCombat(object user,
    string requestId, int round, string order)
{
    mapping ret = ([ "success": 0, "reason": "The encounter is not active." ]);
    mapping records = dispatchRecords(user);
    mapping dispatch = records[requestId];
    mapping previousRound = dispatchCombatRound(dispatch, round);

    if (mappingp(previousRound) && previousRound["order"] == order)
    {
        ret = ([
            "success": 1,
            "reason": "",
            "applied": dispatch["status"] == "encounter" ? 2 : 1,
            "replayed": 1,
            "result": copyDispatchValue(previousRound),
            "dispatch": copyDispatchValue(dispatch)
        ]);
    }
    else if (mappingp(dispatch) && dispatch["status"] == "encounter" &&
        dispatch["encounter round"] == round &&
        user->getCurrentLocation() == dispatch["origin"] &&
        mappingp(dispatch["event data"]) &&
        member(({ "pirates", "bandits" }),
            dispatch["event data"]["type"]) >= 0)
    {
        object vehicle = user->getTraderVehicleById(dispatch["vehicle id"]);
        object travel = getService("travel");
        mapping route = dispatch["route"];
        int enemyStrength = dispatch["enemy strength"];
        int combatContinues = 0;
        mapping result = objectp(travel) ?
            travel->calculateTravelEncounterResult(user, vehicle, route,
                order, round, enemyStrength,
                encounterRollOverridesForTesting) : ([]);

        if (objectp(vehicle) && mappingp(result) && sizeof(result))
        {
            mapping previousDispatch = copyDispatchValue(dispatch);
            string previousVehicleData = vehicle->query("all");
            string receipt = sprintf("%s:encounter:%d", requestId, round);
            int applied = vehicle->applyTravelEncounterResult(receipt,
                result);

            if (applied)
            {
                mixed *rounds = pointerp(dispatch["encounter rounds"]) ?
                    dispatch["encounter rounds"] : ({});
                rounds += ({ copyDispatchValue(result) });
                dispatch["encounter rounds"] = rounds;
                dispatch["last encounter round"] = round;
                dispatch["enemy strength"] =
                    result["enemy strength after"];
                combatContinues = result["continues"] &&
                    member(({ "engage", "guard" }), order) >= 0 &&
                    result["enemy strength after"] > 0;
                if (combatContinues)
                {
                    dispatch["encounter round"] = round + 1;
                }
                else
                {
                    dispatch["status"] = result["continues"] ?
                        "in transit" : "failed";
                    dispatch["event resolution receipt"] =
                        "holding-dispatch-event:" + requestId +
                        ":combat:" + to_string(round);
                }
                records[requestId] = dispatch;

                if (persistDispatchOwner(user))
                {
                    encounterRollOverridesForTesting = ([]);
                    ret = ([
                        "success": 1,
                        "reason": "",
                        "applied": combatContinues ? 2 : 1,
                        "result": copyDispatchValue(result),
                        "dispatch": copyDispatchValue(dispatch)
                    ]);
                }
                else
                {
                    vehicle->set("all", previousVehicleData);
                    records[requestId] = previousDispatch;
                    ret["reason"] =
                        "The encounter result could not be saved.";
                }
            }
            else
            {
                ret["reason"] = "The encounter result could not be applied.";
            }
        }
        else
        {
            ret["reason"] = "The encounter vehicle could not be resolved.";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping resolveHoldingFleetDispatchEvent(object user,
    string requestId, string choice)
{
    mapping ret = ([ "success": 0, "reason": "The event cannot be resolved." ]);
    mapping records = dispatchRecords(user);
    mapping dispatch = records[requestId];
    mapping eventData = mappingp(dispatch) &&
        mappingp(dispatch["event data"]) ? dispatch["event data"] : ([]);
    string eventType = eventData["type"];
    string receipt = "holding-dispatch-event:" + requestId + ":" + choice;

    if (mappingp(dispatch) &&
        dispatch["event resolution receipt"] == receipt &&
        member(({ "in transit", "failed" }), dispatch["status"]) >= 0)
    {
        ret = ([
            "success": 1,
            "reason": "",
            "replayed": 1,
            "continues": dispatch["status"] == "in transit",
            "dispatch": copyDispatchValue(dispatch)
        ]);
    }
    else if (mappingp(dispatch) && dispatch["status"] == "encounter" &&
        user->getCurrentLocation() == dispatch["origin"])
    {
        object vehicle = user->getTraderVehicleById(dispatch["vehicle id"]);
        object trading = getService("trading");
        string previousVehicleData = objectp(vehicle) ?
            vehicle->query("all") : "";
        int previousCash = objectp(trading) ?
            trading->getTradingCash(user) : -1;
        int validChoice = 0;

        if (choice == "bribe" &&
            member(({ "pirates", "bandits" }), eventType) >= 0 &&
            intp(eventData["bribe cost"]) &&
            eventData["bribe cost"] > 0 && previousCash >=
                eventData["bribe cost"])
        {
            validChoice = 1;
        }
        else if (choice == "continue" &&
            member(({ "storm", "merchant", "flotsam", "none" }),
                eventType) >= 0)
        {
            validChoice = 1;
        }

        if (validChoice && objectp(vehicle) && objectp(trading))
        {
            mapping previousDispatch = copyDispatchValue(dispatch);
            int newStatus = 1;
            if (choice == "bribe")
            {
                user->addCash(-eventData["bribe cost"]);
            }
            else if (eventType == "storm")
            {
                vehicle->takeDamage(eventData["damage"]);
                newStatus = !vehicle->isDestroyed();
            }
            else if (eventType == "flotsam")
            {
                user->addCash(eventData["loot"]);
            }
            dispatch["status"] = newStatus ? "in transit" : "failed";
            dispatch["event resolution receipt"] = receipt;
            records[requestId] = dispatch;

            if (persistDispatchOwner(user))
            {
                ret = ([
                    "success": 1,
                    "reason": "",
                    "continues": newStatus,
                    "dispatch": copyDispatchValue(dispatch)
                ]);
            }
            else
            {
                if (sizeof(previousVehicleData))
                {
                    vehicle->set("all", previousVehicleData);
                }
                user->addCash(previousCash - trading->getTradingCash(user));
                records[requestId] = previousDispatch;
                ret["reason"] = "The event result could not be saved.";
            }
        }
        else if (choice == "bribe")
        {
            ret["reason"] = "There is not enough cash to pay the bribe.";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int markHoldingFleetDispatchEncounterNoticeSent(object user,
    string requestId)
{
    int ret = 0;
    mapping records = dispatchRecords(user);
    mapping dispatch = records[requestId];

    if (mappingp(dispatch) && dispatch["status"] == "encounter" &&
        !dispatch["encounter notification sent"])
    {
        mapping previous = copyDispatchValue(dispatch);
        dispatch["encounter notification sent"] = 1;
        records[requestId] = dispatch;
        if (persistDispatchOwner(user))
        {
            ret = 1;
        }
        else
        {
            records[requestId] = previous;
            ret = -1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping arriveHoldingFleetDispatch(object user,
    string requestId)
{
    mapping ret = ([ "success": 0, "reason": "The dispatch is not due." ]);
    mapping records = dispatchRecords(user);
    mapping dispatch = records[requestId];
    object calendar = getService("environment");
    int worldMinute = objectp(calendar) ?
        calendar->worldMinute() : -1;

    if (mappingp(dispatch) && dispatch["status"] == "in transit" &&
        intp(dispatch["arrival minute"]) &&
        worldMinute >= dispatch["arrival minute"])
    {
        object vehicle = user->getTraderVehicleById(dispatch["vehicle id"]);
        if (objectp(vehicle) &&
            (vehicle->getLocation() == dispatch["origin"] ||
                vehicle->getLocation() == dispatch["destination"]) &&
            vehicle->query("home location") == dispatch["origin"])
        {
            mapping previous = copyDispatchValue(dispatch);
            string previousLocation = vehicle->getLocation();
            if (previousLocation == dispatch["origin"])
            {
                vehicle->setLocation(dispatch["destination"]);
            }
            dispatch["status"] = "arrived";
            dispatch["arrived at"] = time();
            dispatch["arrival receipt"] =
                "holding-dispatch-arrival:" + requestId;
            records[requestId] = dispatch;

            if (persistDispatchOwner(user))
            {
                ret = ([
                    "success": 1,
                    "reason": "",
                    "dispatch": copyDispatchValue(dispatch)
                ]);
            }
            else
            {
                vehicle->setLocation(previousLocation);
                records[requestId] = previous;
                ret["reason"] = "The arrival could not be saved.";
            }
        }
        else
        {
            ret["reason"] = "The dispatched vehicle could not be "
                "reconciled.";
        }
    }
    else if (mappingp(dispatch) && dispatch["status"] == "arrived")
    {
        ret = ([
            "success": 1,
            "reason": "",
            "dispatch": copyDispatchValue(dispatch)
        ]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getHoldingFleetDispatchStatus(object user,
    string requestId)
{
    mapping ret = ([ "success": 0, "reason": "Dispatch not found." ]);
    mapping records = dispatchRecords(user);
    mapping dispatch = records[requestId];
    int statusAvailable = 1;

    if (mappingp(dispatch))
    {
        if (dispatch["status"] == "in transit")
        {
            mapping arrival = arriveHoldingFleetDispatch(user, requestId);
            if (arrival["success"])
            {
                dispatch = arrival["dispatch"];
            }
            else
            {
                if (arrival["reason"] != "The dispatch is not due.")
                {
                    statusAvailable = 0;
                    ret["reason"] = arrival["reason"];
                }
            }
        }
        if (statusAvailable && (dispatch["status"] == "in transit" ||
            dispatch["status"] == "encounter" ||
            dispatch["status"] == "arrived" ||
            dispatch["status"] == "delivered"))
        {
            ret = ([
                "success": 1,
                "reason": "",
                "dispatch": copyDispatchValue(dispatch)
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getOwnerHoldingFleetDispatches(object user)
{
    mapping ret = ([]);
    mapping records = copyDispatchValue(dispatchRecords(user));
    mapping statusData = ([]);
    foreach (string requestId, mapping record in records)
    {
        statusData = getHoldingFleetDispatchStatus(user, requestId);
        if (statusData["success"])
        {
            ret[requestId] = statusData["dispatch"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canClaimHoldingFleetDispatch(object user,
    string requestId)
{
    int ret = 0;
    mapping statusData =
        getHoldingFleetDispatchStatus(user, requestId);
    mapping dispatch = mappingp(statusData["dispatch"]) ?
        statusData["dispatch"] : ([]);
    object vehicle = objectp(user) &&
        function_exists("getTraderVehicleById", user) ?
        user->getTraderVehicleById(dispatch["vehicle id"]) : 0;

    if (objectp(vehicle) && dispatch["status"] == "arrived" &&
        vehicle->getLocation() == dispatch["destination"] &&
        cargoMappingsMatch(dispatch["cargo"], vehicle->getCargo()) &&
        destinationWarehouseAvailable(user, dispatch["destination"]) &&
        validDispatchCargo(user, vehicle->getCargo()))
    {
        ret = 1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int restoreDispatchClaim(object user, object vehicle,
    string destination, mapping cargo, mapping warehouse,
    mapping previousRecord, mapping previousRecurringOrder,
    string requestId)
{
    int ret = objectp(vehicle);
    if (ret)
    {
        vehicle->set("cargo", cargo);
        ret = cargoMappingsMatch(cargo, vehicle->getCargo());
    }
    if (ret)
    {
        ret = user->setWarehouseState(destination, warehouse);
    }
    if (ret)
    {
        dispatchRecords(user)[requestId] = previousRecord;
        if (mappingp(previousRecurringOrder))
        {
            mapping orders = recurringDispatchOrders(user);
            orders[previousRecurringOrder["order id"]] =
                previousRecurringOrder;
        }
    }
    if (!ret)
    {
        raise_error("Could not roll back a failed holding fleet delivery.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int pauseRecurringOrderForDispatch(object user,
    string requestId, string reason)
{
    int ret = 0;
    mapping orders = recurringDispatchOrders(user);
    foreach (string orderId, mapping order in orders)
    {
        if (mappingp(order) && order["status"] == "active" &&
            order["active run"] == requestId)
        {
            mapping previous = copyDispatchValue(order);
            order["status"] = "paused";
            order["notice sent"] = 0;
            order["notice reason"] = reason;
            order["paused at"] = time();
            orders[orderId] = order;
            if (persistDispatchOwner(user))
            {
                ret = 1;
            }
            else
            {
                orders[orderId] = previous;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping claimHoldingFleetDispatch(object user,
    string requestId)
{
    mapping ret = ([ "success": 0, "reason": "The dispatch cannot be "
        "claimed." ]);
    mapping statusData =
        getHoldingFleetDispatchStatus(user, requestId);
    mapping dispatch = mappingp(statusData["dispatch"]) ?
        statusData["dispatch"] : ([]);

    if (mappingp(dispatch) && dispatch["status"] == "delivered" &&
        dispatch["delivery receipt"] ==
            "holding-dispatch-delivery:" + requestId)
    {
        ret = ([ "success": 1, "reason": "", "dispatch": dispatch ]);
    }
    else if (canClaimHoldingFleetDispatch(user, requestId) &&
        !(function_exists("personalWarehouseTransferNeedsReconnect", user) &&
            user->personalWarehouseTransferNeedsReconnect()))
    {
        object vehicle = user->getTraderVehicleById(dispatch["vehicle id"]);
        string destination = dispatch["destination"];
        mapping originalCargo = copyDispatchValue(vehicle->getCargo());
        mapping originalWarehouse =
            copyDispatchValue(user->getWarehouseState(destination));
        mapping previousDispatch = copyDispatchValue(dispatch);
        mapping previousRecurringOrder = 0;
        mapping recurringOrders = recurringDispatchOrders(user);
        object warehouse = getService("warehouse");
        int updated = 1;

        foreach (string item, int quantity in originalCargo)
        {
            if (updated && warehouse->addDomainFacilityStockToWarehouse(user,
                item, quantity, destination))
            {
                updated = vehicle->removeCargo(item, quantity) &&
                    vehicle->getCargoQuantity(item) == 0;
            }
            else
            {
                updated = 0;
            }
        }
        if (updated)
        {
            dispatch["status"] = "delivered";
            dispatch["delivered at"] = time();
            dispatch["delivery receipt"] =
                "holding-dispatch-delivery:" + requestId;
            dispatchRecords(user)[requestId] = dispatch;

            foreach (string orderId, mapping order in recurringOrders)
            {
                if (mappingp(order) && order["status"] == "active" &&
                    order["active run"] == requestId)
                {
                    previousRecurringOrder =
                        copyDispatchValue(order);
                    int nextIndex = order["next index"];
                    if (pointerp(order["vehicle queue"]) &&
                        intp(nextIndex) && nextIndex >= 0 &&
                        nextIndex < sizeof(order["vehicle queue"]) &&
                        order["vehicle queue"][nextIndex] ==
                            dispatch["vehicle id"])
                    {
                        order["next index"]++;
                        order["active run"] = "";
                        if (order["next index"] >=
                            sizeof(order["vehicle queue"]))
                        {
                            order["status"] = "stopped";
                            order["stopped at"] = time();
                        }
                    }
                    else
                    {
                        order["status"] = "paused";
                        order["notice sent"] = 0;
                        order["notice reason"] =
                            "The saved queue could not be reconciled "
                            "with its claimed run.";
                        order["paused at"] = time();
                    }
                    recurringOrders[orderId] = order;
                }
            }
            updated = persistDispatchOwner(user);
        }
        if (updated)
        {
            ret = ([
                "success": 1,
                "reason": "",
                "dispatch": copyDispatchValue(dispatch)
            ]);
        }
        else
        {
            restoreDispatchClaim(user, vehicle, destination, originalCargo,
                originalWarehouse, previousDispatch,
                previousRecurringOrder, requestId);
            pauseRecurringOrderForDispatch(user, requestId,
                "The destination warehouse could not accept the "
                "delivery.");
            ret["reason"] =
                "The delivery could not be saved or the destination "
                "warehouse lacks capacity.";
        }
    }
    else if (mappingp(dispatch) && dispatch["status"] == "arrived")
    {
        pauseRecurringOrderForDispatch(user, requestId,
            "The destination warehouse is blocked or cannot accept "
            "the delivery.");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int vehicleMatchesDispatchId(object *vehicles,
    string vehicleId, string expectedLocation, string homeLocation)
{
    int ret = 0;
    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle) && vehicle->query("fleet id") == vehicleId &&
            vehicle->getLocation() == expectedLocation &&
            vehicle->query("home location") == homeLocation)
        {
            ret = 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validDispatchEventData(mapping eventData)
{
    return mappingp(eventData) &&
        member(({ "pirates", "bandits", "storm", "merchant", "flotsam",
            "none" }),
            eventData["type"]) >= 0 &&
        intp(eventData["damage"]) && eventData["damage"] >= 0 &&
        intp(eventData["loot"]) && eventData["loot"] >= 0 &&
        intp(eventData["bribe cost"]) && eventData["bribe cost"] >= 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validDispatchCombatResult(mapping result)
{
    return mappingp(result) &&
        member(({ "engage", "guard", "retreat" }), result["order"]) >= 0 &&
        mappingp(result["rolls"]) &&
        intp(result["damage"]) && result["damage"] >= 0 &&
        intp(result["structure after"]) &&
        result["structure after"] >= 0 &&
        stringp(result["cargo item"]) &&
        intp(result["cargo after"]) && result["cargo after"] >= 0 &&
        intp(result["continues"]) &&
        (result["continues"] == 0 || result["continues"] == 1) &&
        stringp(result["outcome"]) && sizeof(result["outcome"]) &&
        intp(result["loot"]) && result["loot"] == 0 &&
        intp(result["round"]) && result["round"] > 0 &&
        intp(result["enemy strength before"]) &&
        result["enemy strength before"] > 0 &&
        intp(result["enemy strength after"]) &&
        result["enemy strength after"] >= 0 &&
        result["enemy strength after"] <=
        result["enemy strength before"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validDispatchEncounter(mapping dispatch)
{
    int ret = 1;
    if (dispatch["status"] == "encounter" ||
        member(dispatch, "event data"))
    {
        ret = validDispatchEventData(dispatch["event data"]) &&
            getService("travel")->validTravelEventForRoute(
                dispatch["route"], dispatch["event data"]);
    }
    if (ret && dispatch["status"] == "encounter" &&
        member(({ "pirates", "bandits" }),
            dispatch["event data"]["type"]) >= 0)
    {
        ret = intp(dispatch["encounter round"]) &&
            dispatch["encounter round"] > 0 &&
            intp(dispatch["enemy strength"]) &&
            dispatch["enemy strength"] > 0 &&
            pointerp(dispatch["encounter rounds"]);
        if (ret)
        {
            foreach (mapping result in dispatch["encounter rounds"])
            {
                ret &&= validDispatchCombatResult(result);
            }
        }
    }
    if (ret && member(dispatch, "event resolution receipt"))
    {
        ret = stringp(dispatch["event resolution receipt"]) &&
            sizeof(dispatch["event resolution receipt"]);
    }
    if (ret && member(dispatch, "encounter notification sent"))
    {
        ret = intp(dispatch["encounter notification sent"]) &&
            member(({ 0, 1 }), dispatch["encounter notification sent"]) >= 0;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int validHoldingFleetDispatches(mapping records,
    object *vehicles)
{
    int ret = mappingp(records) && pointerp(vehicles);
    if (ret)
    {
        foreach (string requestId, mapping dispatch in records)
        {
            int validStatus = mappingp(dispatch) &&
                member(({ "in transit", "encounter", "arrived",
                    "delivered", "failed" }),
                    dispatch["status"]) >= 0;
            int active = mappingp(dispatch) &&
                member(({ "in transit", "encounter", "arrived" }),
                    dispatch["status"]) >= 0;
            string expectedLocation = mappingp(dispatch) &&
                member(({ "in transit", "encounter" }),
                    dispatch["status"]) >= 0 ? dispatch["origin"] :
                    dispatch["destination"];
            if (!canonicalDispatchId(requestId) || !validStatus ||
                dispatch["request id"] != requestId ||
                !stringp(dispatch["vehicle id"]) ||
                !stringp(dispatch["origin"]) ||
                !stringp(dispatch["destination"]) ||
                !intp(dispatch["departure minute"]) ||
                !intp(dispatch["arrival minute"]) ||
                dispatch["arrival minute"] <=
                    dispatch["departure minute"] ||
                !mappingp(dispatch["route"]) ||
                dispatch["route"]["origin"] != dispatch["origin"] ||
                dispatch["route"]["destination"] !=
                    dispatch["destination"] ||
                !stringp(dispatch["route"]["origin anchor"]) ||
                !stringp(dispatch["route"]["destination anchor"]) ||
                !stringp(dispatch["route"]["type"]) ||
                !intp(dispatch["route"]["days"]) ||
                dispatch["route"]["days"] <= 0 ||
                !intp(dispatch["route"]["danger"]) ||
                dispatch["route"]["danger"] < 0 ||
                dispatch["route"]["danger"] > 100 ||
                !mappingp(dispatch["cargo"]) ||
                !stringp(dispatch["departure receipt"]) ||
                !validDispatchEncounter(dispatch) ||
                (active && !vehicleMatchesDispatchId(vehicles,
                    dispatch["vehicle id"], expectedLocation,
                    dispatch["origin"])))
            {
                ret = 0;
            }
            if (ret && (dispatch["status"] == "arrived" ||
                dispatch["status"] == "delivered"))
            {
                ret = stringp(dispatch["arrival receipt"]) &&
                    dispatch["arrival receipt"] ==
                        "holding-dispatch-arrival:" + requestId;
            }
            if (ret && dispatch["status"] == "delivered")
            {
                ret = stringp(dispatch["delivery receipt"]) &&
                    dispatch["delivery receipt"] ==
                        "holding-dispatch-delivery:" + requestId;
            }
        }
    }
    return ret;
}

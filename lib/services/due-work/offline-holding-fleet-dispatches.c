//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

#define MAX_HOLDING_FLEET_DISPATCHES_PER_OWNER 16
#define MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_PASS 8
#define MAX_HOLDING_FLEET_RECURRING_QUEUE_SIZE 16

/////////////////////////////////////////////////////////////////////////////
private nomask mapping arriveOfflineHoldingFleetVehicle(mapping dispatch,
    mixed *vehicles)
{
    mapping ret = ([ "success": 0, "error": "The dispatched vehicle is "
        "unavailable." ]);
    object vehicle = 0;
    mixed errors = 0;
    int found = 0;

    foreach (mapping record in vehicles)
    {
        if (mappingp(record) && stringp(record["item data"]))
        {
            errors = catch(vehicle =
                clone_object("/lib/items/vehicle.c"); nolog);
            if (!errors && objectp(vehicle))
            {
                errors = catch(vehicle->set("all", record["item data"]);
                    nolog);
            }
            if (!errors && objectp(vehicle) &&
                vehicle->query("fleet id") == dispatch["vehicle id"] &&
                vehicle->getLocation() == dispatch["origin"] &&
                vehicle->query("home location") == dispatch["origin"])
            {
                errors = catch(vehicle->setLocation(
                    dispatch["destination"]); nolog);
                if (!errors)
                {
                    errors = catch(record["item data"] =
                        vehicle->query("all"); nolog);
                }
                found = !errors;
                ret["success"] = found;
                ret["error"] = "";
            }
            if (objectp(vehicle))
            {
                destruct(vehicle);
                vehicle = 0;
            }
        }
        if (found)
        {
            break;
        }
    }

    if (errors)
    {
        ret["success"] = 0;
        ret["error"] = sprintf("Could not stage delegated vehicle arrival: "
            "%O", errors);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping offlineDispatchVehicle(mixed *vehicles,
    string vehicleId)
{
    mapping ret = ([ "vehicle": 0, "record": 0 ]);
    object vehicle = 0;
    mixed errors = 0;

    foreach (mapping record in vehicles)
    {
        if (!objectp(ret["vehicle"]) && mappingp(record) &&
            stringp(record["item data"]))
        {
            errors = catch(vehicle =
                clone_object("/lib/items/vehicle.c"); nolog);
            if (!errors && objectp(vehicle))
            {
                errors = catch(vehicle->set("all", record["item data"]);
                    nolog);
            }
            if (!errors && objectp(vehicle) &&
                vehicle->query("fleet id") == vehicleId)
            {
                ret["vehicle"] = vehicle;
                ret["record"] = record;
                vehicle = 0;
            }
            if (objectp(vehicle))
            {
                destruct(vehicle);
                vehicle = 0;
            }
        }
    }

    if (errors)
    {
        ret["error"] = sprintf("Could not restore a queued shipment "
            "vehicle: %O", errors);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recurringCargoMatches(mapping expected, object vehicle)
{
    int ret = mappingp(expected) && sizeof(expected) &&
        objectp(vehicle);
    mapping actual = ret ? vehicle->getCargo() : ([]);
    if (ret && mappingp(actual) && sizeof(expected) == sizeof(actual))
    {
        foreach (string item, int quantity in expected)
        {
            if (!member(actual, item) || actual[item] != quantity)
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
private nomask int recurringCrewIsBasedAtHolding(object vehicle,
    mapping henchmen, string holding)
{
    int ret = objectp(vehicle);
    mapping savedHenchmen = mappingp(henchmen) ? henchmen : ([]);
    mapping crew = ret ? vehicle->getCrew() : ([]);
    if (ret && mappingp(crew))
    {
        foreach (string slot, mixed workerId in crew)
        {
            if (stringp(workerId) && sizeof(workerId))
            {
                int found = 0;
                foreach (string location in m_indices(savedHenchmen))
                {
                    mapping workers = savedHenchmen[location];
                    if (!found && mappingp(workers) &&
                        member(workers, workerId))
                    {
                        mapping record = workers[workerId];
                        object worker = clone_object(
                            "/lib/realizations/henchman.c");
                        mixed errors = 0;
                        if (mappingp(record) &&
                            stringp(record["follower data"]))
                        {
                            errors = catch(worker->restoreFollowerData(
                                record["follower data"]); nolog);
                        }
                        else
                        {
                            errors = "Invalid saved crew record.";
                        }

                        mapping assignment = !errors ?
                            worker->dutyAssignment() : ([]);
                        found = !errors && worker->location() == holding &&
                            worker->activity() == "vehicle crew" &&
                            mappingp(assignment) &&
                            assignment["duty"] == "vehicle crew" &&
                            assignment["reference"] ==
                                "vehicle crew:" + workerId;
                        if (objectp(worker))
                        {
                            destruct(worker);
                        }
                    }
                }
                if (!found)
                {
                    ret = 0;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validOfflineRecurringOrder(mapping order)
{
    int ret = mappingp(order) && order["version"] == 1 &&
        order["status"] == "active" &&
        stringp(order["order id"]) &&
        stringp(order["origin"]) && sizeof(order["origin"]) &&
        stringp(order["destination"]) && sizeof(order["destination"]) &&
        intp(order["interval minutes"]) &&
        order["interval minutes"] > 0 &&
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
            ret = ret && stringp(requestId) && sizeof(requestId);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recurringRouteStillValid(mapping route, object vehicle)
{
    int ret = mappingp(route) && objectp(vehicle);
    object trading = getService("trading");
    object source = ret && objectp(trading) ?
        trading->getPort(route["origin"]) : 0;
    object destination = ret && objectp(trading) ?
        trading->getPort(route["destination"]) : 0;
    mapping routes = objectp(source) ? source->getTradeRoutes() : ([]);
    mapping currentRoute = mappingp(routes) ?
        routes[route["destination"]] : 0;
    mapping blueprint = getService("vehicle")->
        queryVehicleBlueprint(vehicle->query("vehicle type"));

    ret = ret && objectp(source) && objectp(destination) &&
        route["origin"] == source->getPortName() &&
        route["destination"] == destination->getPortName() &&
        source->getPortAnchor() == route["origin anchor"] &&
        destination->getPortAnchor() == route["destination anchor"] &&
        mappingp(currentRoute) &&
        currentRoute["type"] == route["type"] &&
        currentRoute["days"] == route["days"] &&
        currentRoute["danger"] == route["danger"] &&
        destination->getPortAnchor() == route["destination anchor"] &&
        mappingp(blueprint) && blueprint["route type"] == route["type"];
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recurringDestinationAvailable(mapping trader,
    string destination, mapping cargo)
{
    int ret = 0;
    mapping company = mappingp(trader["company"]) ?
        trader["company"] : ([]);
    mapping warehouses = mappingp(company["warehouses"]) ?
        company["warehouses"] : ([]);
    mapping warehouse = warehouses[destination];

    if (mappingp(warehouse) && intp(warehouse["capacity"]) &&
        mappingp(warehouse["inventory"]) &&
        intp(warehouse["rent paid"]) &&
        warehouse["rent paid"] > time())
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
private nomask int canonicalOfflineDispatchId(string requestId)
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
private nomask mapping pruneOfflineDispatchRecords(mapping dispatches)
{
    mapping ret = ([]);
    if (mappingp(dispatches))
    {
        ret = dispatches + ([]);
        string *terminal = filter(m_indices(ret),
            (: mappingp($2[$1]) &&
                member(({ "delivered", "failed" }),
                    $2[$1]["status"]) >= 0 :), ret);
        terminal = sort_array(terminal, (: $1 < $2 :));
        while (sizeof(ret) >= 64 && sizeof(terminal))
        {
            m_delete(ret, terminal[0]);
            terminal = terminal[1..];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void pauseOfflineRecurringOrder(mapping order,
    string reason)
{
    order["status"] = "paused";
    order["notice sent"] = 0;
    order["notice reason"] = reason;
    order["paused at"] = time();
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping startOfflineRecurringDispatch(mapping trader,
    mapping order, mixed *vehicles, mapping henchmen, int worldMinute)
{
    mapping ret = ([ "success": 0, "error": "The next queued vehicle is "
        "unavailable." ]);
    int index = order["next index"];
    string vehicleId = order["vehicle queue"][index];
    string requestId = order["run request ids"][index];
    mapping route = order["routes"][vehicleId];
    mapping cargo = order["cargo snapshots"][vehicleId];
    mapping vehicleData = offlineDispatchVehicle(vehicles, vehicleId);
    object vehicle = vehicleData["vehicle"];
    mapping company = trader["company"];
    mapping dispatches =
        mappingp(company["holding fleet dispatches"]) ?
        company["holding fleet dispatches"] : ([]);
    mapping nextDispatches = pruneOfflineDispatchRecords(dispatches);

    if (objectp(vehicle) && mappingp(vehicleData["record"]) &&
        route["vehicle id"] == vehicleId &&
        route["origin"] == order["origin"] &&
        route["destination"] == order["destination"] &&
        vehicle->getLocation() == order["origin"] &&
        (!stringp(vehicle->query("home location")) ||
            vehicle->query("home location") == order["origin"]) &&
        recurringCrewIsBasedAtHolding(vehicle, henchmen,
            order["origin"]) &&
        recurringCargoMatches(cargo, vehicle) &&
        recurringRouteStillValid(route, vehicle) &&
        recurringDestinationAvailable(trader, order["destination"], cargo) &&
        canonicalOfflineDispatchId(requestId) &&
        !member(dispatches, requestId) && sizeof(nextDispatches) < 64)
    {
        mapping encounter = getService("holdingFleetDispatch")->
            getRecurringDispatchEncounterForDueWork(vehicle, route,
                order["destination"],
                company["travel encounter cooldowns"]);
        int encounterTriggered = encounter["roll"] < route["danger"];
        mapping record = ([
            "version": 1,
            "request id": requestId,
            "status": encounterTriggered ? "encounter" : "in transit",
            "vehicle id": vehicleId,
            "origin": order["origin"],
            "destination": order["destination"],
            "route": order["routes"][vehicleId] + ([]),
            "cargo": order["cargo snapshots"][vehicleId] + ([]),
            "departure minute": worldMinute,
            "arrival minute": worldMinute + route["days"] * 1440,
            "departure receipt": "holding-dispatch-departed:" + requestId,
            "recurring order id": order["order id"]
        ]);
        if (encounterTriggered)
        {
            record["event data"] = encounter["event data"];
            company["travel encounter cooldowns"] =
                getService("travel")->updatedTravelEncounterCooldowns(
                    company["travel encounter cooldowns"],
                    encounter["event data"], worldMinute);
            if (member(({ "pirates", "bandits" }),
                encounter["event data"]["type"]) >= 0)
            {
                record["encounter round"] = 1;
                record["enemy strength"] =
                    3 + route["danger"] / 40;
                record["encounter rounds"] = ({});
            }
            pauseOfflineRecurringOrder(order,
                "A shipment encounter needs owner resolution.");
        }
        if (!stringp(vehicle->query("home location")) ||
            !sizeof(vehicle->query("home location")))
        {
            vehicle->set("home location", order["origin"]);
        }
        vehicleData["record"]["item data"] = vehicle->query("all");
        nextDispatches[requestId] = record;
        company["holding fleet dispatches"] = nextDispatches;
        order["active run"] = requestId;
        order["next dispatch minute"] =
            worldMinute + order["interval minutes"];
        ret["success"] = 1;
        ret["error"] = "";
    }
    if (objectp(vehicle))
    {
        destruct(vehicle);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping processOfflineRecurringDispatchOrders(
    mapping trader, mapping henchmen, int worldMinute, int workLimit)
{
    mapping ret = ([ "success": 1, "processed": 0, "error": "" ]);
    mapping company = mappingp(trader["company"]) ?
        trader["company"] : ([]);
    mapping orders = mappingp(company["holding fleet recurring orders"]) ?
        company["holding fleet recurring orders"] : ([]);
    mapping dispatches =
        mappingp(company["holding fleet dispatches"]) ?
        company["holding fleet dispatches"] : ([]);
    mixed *vehicles = pointerp(trader["vehicles"]) ?
        trader["vehicles"] : ({});
    string *orderIds = sort_array(m_indices(orders),
        (: $1 < $2 :));
    int processed = 0;

    foreach (string orderId in orderIds)
    {
        mapping order = orders[orderId];
        if (processed < MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_PASS &&
            processed < workLimit &&
            mappingp(order) && order["status"] == "active" &&
            !validOfflineRecurringOrder(order))
        {
            pauseOfflineRecurringOrder(order,
                "The saved recurring order is invalid and needs review.");
            orders[orderId] = order;
            processed++;
        }
        else if (processed < MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_PASS &&
            processed < workLimit &&
            mappingp(order) && order["status"] == "active" &&
            (!stringp(order["active run"]) ||
                !sizeof(order["active run"])) &&
            intp(order["next dispatch minute"]) &&
            order["next dispatch minute"] <= worldMinute)
        {
            int index = order["next index"];
            if (pointerp(order["vehicle queue"]) &&
                intp(index) && index >= 0 &&
                index < sizeof(order["vehicle queue"]))
            {
                string vehicleId = order["vehicle queue"][index];
                mapping cargo =
                    mappingp(order["cargo snapshots"]) ?
                    order["cargo snapshots"][vehicleId] : ([]);
                if (!recurringDestinationAvailable(trader,
                    order["destination"], cargo))
                {
                    pauseOfflineRecurringOrder(order,
                        "The destination warehouse lease or capacity "
                        "is blocked.");
                    processed++;
                }
                else
                {
                    mapping started = startOfflineRecurringDispatch(
                        trader, order, vehicles, henchmen, worldMinute);
                    if (started["success"])
                    {
                        orders[orderId] = order;
                        processed++;
                    }
                    else
                    {
                        pauseOfflineRecurringOrder(order,
                            "The next queued vehicle or authored route is "
                            "no longer eligible.");
                        orders[orderId] = order;
                        processed++;
                    }
                }
            }
            else
            {
                order["status"] = "stopped";
                order["stopped at"] = time();
                orders[orderId] = order;
                processed++;
            }
        }
        else if (processed < MAX_HOLDING_FLEET_RECURRING_ORDERS_PER_PASS &&
            mappingp(order) && order["status"] == "active" &&
            stringp(order["active run"]) && sizeof(order["active run"]))
        {
            mapping dispatch = dispatches[order["active run"]];
            if (mappingp(dispatch) && dispatch["status"] == "encounter")
            {
                pauseOfflineRecurringOrder(order,
                    "A shipment encounter needs owner resolution.");
                orders[orderId] = order;
                processed++;
            }
            else if (mappingp(dispatch) && dispatch["status"] == "failed")
            {
                pauseOfflineRecurringOrder(order,
                    "The active shipment failed and needs owner review.");
                orders[orderId] = order;
                processed++;
            }
            else if (mappingp(dispatch) && dispatch["status"] == "arrived")
            {
                mapping cargo = dispatch["cargo"];
                if (!recurringDestinationAvailable(trader,
                    order["destination"], cargo))
                {
                    pauseOfflineRecurringOrder(order,
                        "The destination warehouse lease or capacity "
                        "is blocked.");
                    orders[orderId] = order;
                    processed++;
                }
            }
        }
    }
    ret["processed"] = processed;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping processOfflineHoldingFleetDispatches(
    mapping trader, mapping henchmen, int worldMinute)
{
    mapping ret = ([ "success": 1, "processed": 0, "error": "" ]);
    mapping company = mappingp(trader["company"]) ?
        trader["company"] : ([]);
    mapping dispatches =
        mappingp(company["holding fleet dispatches"]) ?
        company["holding fleet dispatches"] : ([]);
    mixed *vehicles = pointerp(trader["vehicles"]) ?
        trader["vehicles"] : ({});
    string *requestIds = sort_array(m_indices(dispatches),
        (: $1 < $2 :));

    foreach (string requestId in requestIds)
    {
        mapping dispatch = dispatches[requestId];
        if (ret["processed"] < MAX_HOLDING_FLEET_DISPATCHES_PER_OWNER &&
            mappingp(dispatch) && dispatch["status"] == "in transit" &&
            intp(dispatch["arrival minute"]) &&
            dispatch["arrival minute"] <= worldMinute)
        {
            mapping arrival = arriveOfflineHoldingFleetVehicle(dispatch,
                vehicles);
            if (arrival["success"])
            {
                dispatch["status"] = "arrived";
                dispatch["arrived at"] = time();
                dispatch["arrival receipt"] =
                    "holding-dispatch-arrival:" + requestId;
                dispatches[requestId] = dispatch;
                ret["processed"]++;
            }
            else
            {
                ret["success"] = 0;
                ret["error"] = arrival["error"];
            }
        }
    }
    mapping recurring = processOfflineRecurringDispatchOrders(trader,
        henchmen, worldMinute,
        MAX_HOLDING_FLEET_DISPATCHES_PER_OWNER - ret["processed"]);
    ret["processed"] += recurring["processed"];
    return ret;
}

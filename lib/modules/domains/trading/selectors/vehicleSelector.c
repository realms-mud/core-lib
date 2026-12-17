//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private object SubselectorObj;
private int justDisplayedStatus = 0;

/////////////////////////////////////////////////////////////////////////////
public nomask void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Main Menu";
    Type = "Vehicle Management";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int nextMenuOption(mapping menu)
{
    int ret = 1;
    while (member(menu, to_string(ret)))
    {
        ret++;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasLocalVehicleCargo()
{
    int ret = 0;
    object *vehicles = objectp(User) ?
        User->getVehiclesAtLocation(Location) : ({});
    if (pointerp(vehicles))
    {
        foreach (object vehicle in vehicles)
        {
            if (objectp(vehicle) && sizeof(vehicle->getCargo()))
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int hasRecurringDispatchCandidates(object dispatchService)
{
    int ret = 0;
    mapping destinationCounts = ([]);
    object *vehicles = objectp(User) ?
        User->getVehiclesAtLocation(Location) : ({});
    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle) && sizeof(vehicle->getCargo()))
        {
            string vehicleId = User->getTraderVehicleId(vehicle);
            mapping routes =
                dispatchService->getAvailableHoldingFleetDispatchRoutes(
                    User, vehicleId);
            foreach (string destination in m_indices(routes))
            {
                destinationCounts[destination] =
                    intp(destinationCounts[destination]) ?
                    destinationCounts[destination] + 1 : 1;
            }
        }
    }
    foreach (string destination in m_indices(destinationCounts))
    {
        ret ||= destinationCounts[destination] >= 2;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void addHoldingFleetDispatchEntries()
{
    object dispatchService = getService("holdingFleetDispatch");
    if (objectp(User) && objectp(dispatchService))
    {
        object calendar = getService("environment");
        if (objectp(calendar))
        {
            dispatchService->processDueHoldingFleetRecurringOrders(User,
                calendar->worldMinute());
        }
        object *vehicles = User->getVehiclesAtLocation(Location);
        foreach (object vehicle in vehicles)
        {
            if (objectp(vehicle) && sizeof(vehicle->getCargo()))
            {
                string vehicleId = User->getTraderVehicleId(vehicle);
                mapping routes =
                    dispatchService->getAvailableHoldingFleetDispatchRoutes(
                        User, vehicleId);
                foreach (string destination in sort_array(
                    m_indices(routes), (: $1 < $2 :)))
                {
                    mapping route = routes[destination];
                    string vehicleName = vehicle->query("name") ||
                        "Vehicle";
                    Data[to_string(nextMenuOption(Data))] = ([
                        "name": sprintf("Dispatch %s to %s (%d days)",
                            vehicleName, destination, route["days"]),
                        "type": "holding fleet dispatch",
                        "vehicle id": vehicleId,
                        "destination": destination,
                        "description": sprintf("Dispatch %s with its cargo "
                            "from %s to %s using the registered %s route. "
                            "Arrival is due in %d in-game day(s).\n",
                            vehicleName, Location, destination,
                            route["type"], route["days"]),
                        "canShow": 1
                    ]);
                }
            }
        }

        if (hasRecurringDispatchCandidates(dispatchService))
        {
            Data[to_string(nextMenuOption(Data))] = ([
                "name": "Create Recurring Shipment Batch",
                "type": "create recurring shipment",
                "description": "Choose a destination, interval, and finite "
                    "queue of already-loaded local vehicles.\n",
                "canShow": 1
            ]);
        }

        mapping recurringOrders =
            dispatchService->getOwnerHoldingFleetRecurringOrders(User);
        foreach (string orderId, mapping order in recurringOrders)
        {
            if (order["origin"] == Location &&
                member(({ "active", "paused" }), order["status"]) >= 0)
            {
                if (order["status"] == "paused")
                {
                    int notice = dispatchService->
                        markHoldingFleetRecurringNoticeSent(User, orderId);
                    if (notice)
                    {
                        tell_object(User, notice > 0 ?
                            sprintf("Recurring shipment %s is paused: %s\n",
                                orderId, order["notice reason"]) :
                            sprintf("Recurring shipment %s needs review; "
                                "its pause notice could not be saved.\n",
                                orderId));
                    }
                    Data[to_string(nextMenuOption(Data))] = ([
                        "name": sprintf("Resume recurring shipment %s",
                            orderId),
                        "type": "resume recurring shipment",
                        "order id": orderId,
                        "description": "Resume after resolving the "
                            "reported shipment block.\n",
                        "canShow": 1
                    ]);
                }
                Data[to_string(nextMenuOption(Data))] = ([
                    "name": sprintf("Stop recurring shipment %s",
                        orderId),
                    "type": "stop recurring shipment",
                    "order id": orderId,
                    "description": sprintf("Status: %s. %d of %d queued "
                        "vehicle(s) remain.\n", order["status"],
                        sizeof(order["vehicle queue"]) -
                            order["next index"],
                        sizeof(order["vehicle queue"])),
                    "canShow": 1
                ]);
            }
        }

        mapping dispatches =
            dispatchService->getOwnerHoldingFleetDispatches(User);
        foreach (string requestId, mapping dispatch in dispatches)
        {
            if (dispatch["origin"] == Location &&
                member(({ "in transit", "arrived" }),
                    dispatch["status"]) >= 0)
            {
                int arrived = dispatch["status"] == "arrived";
                Data[to_string(nextMenuOption(Data))] = ([
                    "name": arrived ?
                        sprintf("Claim delivery at %s",
                            dispatch["destination"]) :
                        sprintf("Check dispatch to %s",
                            dispatch["destination"]),
                    "type": arrived ? "claim holding fleet dispatch" :
                        "check holding fleet dispatch",
                    "request id": requestId,
                    "description": arrived ?
                        sprintf("Transfer the delivered cargo from %s "
                            "into its active port warehouse.\n",
                            dispatch["destination"]) :
                        sprintf("Review the dispatch status and expected "
                            "arrival at %s.\n", dispatch["destination"]),
                    "canShow": !arrived ||
                        dispatchService->canClaimHoldingFleetDispatch(
                            User, requestId)
                ]);
            }
            else if (dispatch["origin"] == Location &&
                dispatch["status"] == "encounter")
            {
                int notice = dispatchService->
                    markHoldingFleetDispatchEncounterNoticeSent(User,
                        requestId);
                if (notice)
                {
                    tell_object(User, notice > 0 ?
                        sprintf("Your delegated dispatch %s encountered "
                            "%s. It is paused at %s; resolve the encounter "
                            "in the holding fleet menu before its route "
                            "can continue.\n",
                            requestId, dispatch["event data"]["type"],
                            Location) :
                        sprintf("Your delegated dispatch %s needs encounter "
                            "resolution. Its notice could not be saved; "
                            "resolve it from the holding fleet menu.\n",
                            requestId));
                }
                Data[to_string(nextMenuOption(Data))] = ([
                    "name": sprintf("Resolve %s encounter",
                        dispatch["event data"]["type"]),
                    "type": "resolve holding fleet encounter",
                    "request id": requestId,
                    "description": sprintf("Resolve the pending %s event "
                        "for the delegated vehicle before its route can "
                        "continue.\n", dispatch["event data"]["type"]),
                    "canShow": 1
                ]);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object Service = getService("vehicleManagement");
    if (Service)
    {
        Data = Service->getVehicleMenu(User, Location);
    }
    addHoldingFleetDispatchEntries();
    if (hasLocalVehicleCargo())
    {
        mapping pendingJourney =
            getService("travel")->getPendingJourney(User);
        int journeyPending = mappingp(pendingJourney) &&
            sizeof(pendingJourney);
        foreach (object vehicle in User->getVehiclesAtLocation(Location))
        {
            journeyPending ||= objectp(vehicle) &&
                getService("holdingFleetDispatch")->
                    isVehicleLockedForDispatch(User, vehicle);
        }
        Data[to_string(nextMenuOption(Data))] = ([
            "name": "Discard Cargo",
            "type": "discard cargo",
            "description": journeyPending ?
                "Cargo cannot be discarded while a journey is pending.\n" :
                "Permanently discard cargo from a local vehicle.\n",
            "canShow": !journeyPending
        ]);
    }
    Data[to_string(nextMenuOption(Data))] = ([
        "name": "Exit Vehicle Management Menu",
        "type": "exit",
        "description": "This option lets you exit the vehicle management menu.\n",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User)
    {
        ret = (Data[selection]["type"] == "exit") || (selection == "abort");

        if (!ret && Data[selection]["canShow"])
        {
            string type = Data[selection]["type"];
            ret = 0;

            switch(type)
            {
                case "purchase":
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/trading/selectors/vehiclePurchaseSelector.c");
                    SubselectorObj->setLocation(Location);
                    break;
                }
                case "hull fabrication":
                case "hull projects":
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/trading/selectors/"
                        "hullConstructionSelector.c");
                    SubselectorObj->setLocation(Location);
                    SubselectorObj->setYard(Data[selection]["yard"]);
                    break;
                }
                case "view":
                {
                    object *vehicles = User->getVehiclesAtLocation(Location);
                    foreach(object vehicle in vehicles)
                    {
                        if (objectp(vehicle))
                        {
                            tell_object(User, vehicle->getVehicleStatus(User));
                        }
                    }
                    justDisplayedStatus = 1;
                    ret = -1;
                    break;
                }
                case "manage":
                {
                    object vehicle = Data[selection]["vehicle"];
                    if (objectp(vehicle))
                    {
                        SubselectorObj = clone_object(
                            "/lib/modules/domains/trading/selectors/vehicleEnhanceSelector.c");
                        SubselectorObj->setLocation(Location);
                        SubselectorObj->setVehicle(vehicle);
                    }
                    break;
                }
                case "discard cargo":
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/trading/selectors/"
                        "dropCargoSelector.c");
                    SubselectorObj->setLocation(Location);
                    break;
                }
                case "holding fleet dispatch":
                {
                    string requestId = sprintf("holding-dispatch-%d-%d",
                        time(), random(1000000000));
                    mapping result = getService("holdingFleetDispatch")->
                        startHoldingFleetDispatch(User, requestId,
                            Data[selection]["vehicle id"],
                            Data[selection]["destination"]);
                    tell_object(User, result["success"] ?
                        sprintf("Dispatch %s has begun; its vehicle will "
                            "remain at %s until the registered route is "
                            "complete.\n", requestId, Location) :
                        sprintf("Dispatch could not start: %s\n",
                            result["reason"]));
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
                case "create recurring shipment":
                {
                    SubselectorObj = clone_object(
                        "/lib/modules/domains/trading/selectors/"
                        "holdingFleetRecurringSelector.c");
                    SubselectorObj->setLocation(Location);
                    break;
                }
                case "stop recurring shipment":
                {
                    mapping result = getService("holdingFleetDispatch")->
                        stopHoldingFleetRecurringOrder(User,
                            Data[selection]["order id"]);
                    tell_object(User, result["success"] ?
                        "The recurring shipment has been stopped.\n" :
                        sprintf("The shipment could not be stopped: %s\n",
                            result["reason"]));
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
                case "resume recurring shipment":
                {
                    mapping result = getService("holdingFleetDispatch")->
                        resumeHoldingFleetRecurringOrder(User,
                            Data[selection]["order id"]);
                    tell_object(User, result["success"] ?
                        "The recurring shipment has resumed.\n" :
                        sprintf("The shipment cannot resume: %s\n",
                            result["reason"]));
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
                case "check holding fleet dispatch":
                {
                    mapping result = getService("holdingFleetDispatch")->
                        getHoldingFleetDispatchStatus(User,
                            Data[selection]["request id"]);
                    if (result["success"])
                    {
                        mapping dispatch = result["dispatch"];
                        tell_object(User, sprintf("Dispatch %s is %s "
                            "from %s to %s.\n",
                            dispatch["request id"], dispatch["status"],
                            dispatch["origin"], dispatch["destination"]));
                    }
                    else
                    {
                        tell_object(User, sprintf("Dispatch status "
                            "unavailable: %s\n", result["reason"]));
                    }
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
                case "resolve holding fleet encounter":
                {
                    mapping dispatch =
                        getService("holdingFleetDispatch")->
                            getHoldingFleetDispatchStatus(User,
                                Data[selection]["request id"])["dispatch"];
                    object vehicle = mappingp(dispatch) ?
                        User->getTraderVehicleById(dispatch["vehicle id"]) :
                        0;
                    if (objectp(vehicle) && mappingp(dispatch))
                    {
                        SubselectorObj = clone_object(
                            "/lib/modules/domains/trading/selectors/"
                            "travelEventSelector.c");
                        SubselectorObj->setVehicle(vehicle);
                        SubselectorObj->setRouteInfo(dispatch["route"]);
                        SubselectorObj->setDestination(
                            dispatch["destination"]);
                        SubselectorObj->setJourneyId(
                            dispatch["request id"]);
                        SubselectorObj->setJourneyEncounterProgress(dispatch);
                        SubselectorObj->setJourneyEventData(
                            dispatch["event data"]);
                        SubselectorObj->setHoldingFleetDispatchId(
                            dispatch["request id"]);
                    }
                    else
                    {
                        tell_object(User, "The delegated encounter is no "
                            "longer available.\n");
                        setUpUserForSelection();
                        tell_object(User, displayMessage());
                    }
                    break;
                }
                case "claim holding fleet dispatch":
                {
                    mapping result = getService("holdingFleetDispatch")->
                        claimHoldingFleetDispatch(User,
                            Data[selection]["request id"]);
                    tell_object(User, result["success"] ?
                        "Delivered cargo was transferred to the destination "
                        "warehouse.\n" :
                        sprintf("Delivery could not be claimed: %s\n",
                            result["reason"]));
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
                case "repair":
                {
                    object vehicle = Data[selection]["vehicle"];
                    int current = objectp(vehicle) ?
                        vehicle->getCurrentStructure() : 0;
                    int maximum = objectp(vehicle) ?
                        vehicle->getMaxStructure() : 0;
                    int cost = (maximum - current) * 5;
                    object vehicleMgmt = getService("vehicleManagement");

                    if (objectp(vehicleMgmt) &&
                        vehicleMgmt->repairVehicle(User, vehicle, Location))
                    {
                        string vehicleName = vehicle->query("name") ||
                            "Vehicle";
                        tell_object(User, configuration->decorate(
                            sprintf("%s has been fully repaired for "
                                "%d gold.", vehicleName, cost),
                            "success", "quests",
                            colorConfiguration) + "\n");
                        catch(User->notifyCustomEvent("onVehicleRepaired");
                            nolog);
                    }
                    else
                    {
                        string failureMessage =
                            (getService("trading")->getTradingCash(User) <
                                cost) ?
                            "You cannot afford this repair." :
                            "This vehicle can no longer be repaired here.";
                        tell_object(User, configuration->decorate(
                            failureMessage,
                            "failure", "selector",
                            colorConfiguration) + "\n");
                    }
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
                case "sell":
                {
                    object vehicle = Data[selection]["vehicle"];
                    int sellPrice = Data[selection]["sell price"];
                    if (objectp(vehicle) &&
                        vehicle->getUsedSpace() == 0)
                    {
                        string vehicleName = vehicle->query("name") ||
                            "Vehicle";
                        if (User->removeVehicle(vehicle))
                        {
                            User->addCash(sellPrice);
                            tell_object(User, configuration->decorate(
                                sprintf("You sold %s for %d gold.",
                                    vehicleName, sellPrice),
                                "success", "quests",
                                colorConfiguration) + "\n");
                        }
                        else
                        {
                            tell_object(User, configuration->decorate(
                                "This vehicle is no longer available for "
                                "sale.",
                                "failure", "selector",
                                colorConfiguration) + "\n");
                        }
                    }
                    else
                    {
                        tell_object(User, configuration->decorate(
                            "Cannot sell this vehicle. Unload "
                            "cargo first.",
                            "failure", "selector",
                            colorConfiguration) + "\n");
                    }
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                    break;
                }
            }

            if (SubselectorObj)
            {
                move_object(SubselectorObj, User);
                SubselectorObj->registerEvent(this_object());
                SubselectorObj->initiateSelector(User);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    if (User)
    {
        setUpUserForSelection();
        tell_object(User, displayMessage());
    }
    caller->cleanUp();
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay()
{
    int ret = objectp(SubselectorObj) || justDisplayedStatus;
    if (justDisplayedStatus)
    {
        justDisplayedStatus = 0;
    }
    return ret;
}

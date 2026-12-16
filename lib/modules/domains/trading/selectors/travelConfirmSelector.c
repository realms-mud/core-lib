//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object SubselectorObj;
private string Destination;
private mapping RouteInfo;
private int TravelCost;
private object SelectedVehicle;
private string Origin;
private string eventForTesting;
private mapping encounterRollOverrides = ([]);
private string JourneyId;
private mapping PendingJourney = ([]);
private int journeyArrived;
private mapping HaulingPolicy = ([]);

/////////////////////////////////////////////////////////////////////////////
public nomask void setDestination(string dest)
{
    Destination = dest;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setRouteInfo(mapping info)
{
    RouteInfo = info;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setTravelCost(int cost)
{
    TravelCost = cost;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setEventTypeForTesting(string eventType)
{
    eventForTesting = eventType;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setEncounterRollsForTesting(mapping rolls)
{
    encounterRollOverrides = mappingp(rolls) ? rolls + ([]) : ([]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setPendingJourney(mapping journey)
{
    if (mappingp(journey) && sizeof(journey))
    {
        PendingJourney = journey;
        JourneyId = journey["request id"];
        Origin = journey["origin"];
        Destination = journey["destination"];
        RouteInfo = journey["route info"];
        TravelCost = journey["travel cost"];
    }
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    SuppressColon = 1;
    Description = "Travel Confirmation";
    Type = "Travel";
    Data = ([]);
    journeyArrived = 0;
    HaulingPolicy = ([]);
}

/////////////////////////////////////////////////////////////////////////////
private void addPendingJourneyOptions()
{
    Description = sprintf("A journey from %s to %s is in progress.",
        capitalize(Origin), capitalize(Destination));
    Data["1"] = ([
        "name": "Resume Pending Journey",
        "type": "resume",
        "description": "Resolve a pending event or complete arrival when "
            "travel time has elapsed.",
        "canShow": 1
    ]);
    Data["2"] = ([
        "name": "Return to Trading",
        "type": "exit",
        "description": "Leave this menu without changing the journey.",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    int counter = 1;

    if (mappingp(PendingJourney) && sizeof(PendingJourney))
    {
        addPendingJourneyOptions();
    }
    else
    {
    if (!stringp(Origin) || !sizeof(Origin))
    {
        Origin = User->getCurrentLocation();
    }

    string portName = Origin;
    object *vehicles = User->getVehiclesAtLocation(portName);
    object *compatible = ({});

    foreach(object vehicle in vehicles)
    {
        if (objectp(vehicle))
        {
            mapping blueprint = vehicle->getBlueprint();
            if (mappingp(blueprint) && member(blueprint, "route type") &&
                blueprint["route type"] == RouteInfo["type"])
            {
                compatible += ({ vehicle });
            }
        }
    }

    string vehicleDesc = "None available";
    int selectedVehicleFound = 0;
    if (sizeof(compatible))
    {
        foreach(object vehicle in compatible)
        {
            if (vehicle == SelectedVehicle)
            {
                selectedVehicleFound = 1;
            }
        }
        if (!selectedVehicleFound)
        {
            SelectedVehicle = compatible[0];
        }
        mapping bp = SelectedVehicle->getBlueprint();
        vehicleDesc = sprintf("%s (Capacity: %d/%d, Protection: %d)",
            bp["display name"],
            SelectedVehicle->getUsedSpace(),
            SelectedVehicle->getCapacity(),
            SelectedVehicle->getTradeProtection());
    }
    else
    {
        SelectedVehicle = 0;
    }

    string haulingDescription = "";
    if (mappingp(HaulingPolicy) && sizeof(HaulingPolicy))
    {
        haulingDescription = sprintf("\nSale shipment: %d units of %s; "
            "minimum price %d per unit. Unsold cargo remains aboard.",
            HaulingPolicy["max batch"], HaulingPolicy["item"],
            HaulingPolicy["minimum sell price"]);
    }

    Description = sprintf("Travel Confirmation:\n") +
        configuration->decorate(
            format(sprintf("Travel from %s to %s via %s route. "
                "The journey will take %d days and cost %d gold. "
                "Danger level: %d%%.\nVehicle: %s%s",
                capitalize(User->getCurrentLocation()),
                capitalize(Destination),
                RouteInfo["type"],
                RouteInfo["days"],
                TravelCost,
                RouteInfo["danger"],
                vehicleDesc, haulingDescription), 78),
            "description", "selector", colorConfiguration);

    Data[to_string(counter++)] = ([
        "name": sizeof(HaulingPolicy) ?
            sprintf("Confirm Shipment to %s", capitalize(Destination)) :
            sprintf("Confirm Travel to %s", capitalize(Destination)),
        "type": "confirm",
        "description": sizeof(HaulingPolicy) ?
            sprintf("Dispatch the approved sale shipment to %s. Cargo will "
                "only sell at or above %d per unit.",
                capitalize(Destination),
                HaulingPolicy["minimum sell price"]) :
            sprintf("Begin the journey to %s. This will cost %d gold and "
                "take %d days.", capitalize(Destination), TravelCost,
                RouteInfo["days"]),
        "canShow": (sizeof(compatible) > 0 &&
            getService("trading")->getTradingCash(User) >= TravelCost)
    ]);

    if (objectp(SelectedVehicle) &&
        function_exists("getCargo", SelectedVehicle))
    {
        object destinationPort = getService("trading")->getPort(Destination);
        object warehouseService = getService("warehouse");
        mapping cargo = SelectedVehicle->getCargo();
        if (objectp(destinationPort) && mappingp(cargo))
        {
            foreach (string item, int quantity in cargo)
            {
                mapping quote = destinationPort->previewLocalMarketOrder(
                    item, 1, "sell");
                if (intp(quantity) && quantity > 0 &&
                    mappingp(quote) && quote["valid"] &&
                    intp(quote["last unit price"]) &&
                    quote["last unit price"] > 0)
                {
                    Data[to_string(counter++)] = ([
                        "name": sprintf("Ship %d units of %s (minimum %d "
                            "per unit)", quantity, item,
                            quote["last unit price"]),
                        "type": "select hauling item",
                        "item": item,
                        "quantity": quantity,
                        "minimum sell price": quote["last unit price"],
                        "canShow": 1
                    ]);
                }
            }
        }

        mapping lease = objectp(warehouseService) ?
            warehouseService->getWarehouseLeaseStatus(User, Origin) : ([]);
        mapping warehouse = function_exists("getWarehouse", User) ?
            User->getWarehouse(Origin) : ([]);
        mapping inventory = mappingp(warehouse) &&
            mappingp(warehouse["inventory"]) ?
            warehouse["inventory"] : ([]);
        int freeSpace = SelectedVehicle->getFreeSpace();
        if (objectp(destinationPort) && mappingp(lease) &&
            lease["active"] && freeSpace > 0)
        {
            foreach (string item, int stock in inventory)
            {
                int quantity = stock < freeSpace ? stock : freeSpace;
                mapping quote = destinationPort->previewLocalMarketOrder(
                    item, 1, "sell");
                if (intp(stock) && stock > 0 && quantity > 0 &&
                    mappingp(quote) && quote["valid"] &&
                    intp(quote["last unit price"]) &&
                    quote["last unit price"] > 0)
                {
                    Data[to_string(counter++)] = ([
                        "name": sprintf("Load %d units of %s from warehouse "
                            "(minimum %d per unit)", quantity, item,
                            quote["last unit price"]),
                        "type": "select warehouse hauling item",
                        "item": item,
                        "quantity": quantity,
                        "reserve floor":
                            SelectedVehicle->getCargoQuantity(item),
                        "minimum sell price": quote["last unit price"],
                        "canShow": 1
                    ]);
                }
            }
        }
    }
    if (sizeof(HaulingPolicy))
    {
        Data[to_string(counter++)] = ([
            "name": "Travel without a sale shipment",
            "type": "clear hauling item",
            "canShow": 1
        ]);
    }

    if (sizeof(compatible) > 1)
    {
        foreach(object vehicle in compatible)
        {
            mapping bp = vehicle->getBlueprint();
            Data[to_string(counter++)] = ([
                "name": sprintf(                "Select %s", bp["display name"]),
                "type": "select vehicle",
                "vehicle": vehicle,
                "description": sprintf("Use %s for this journey. "
                    "Cargo: %d/%d, Protection: %d, Speed: %d",
                    bp["display name"],
                    vehicle->getUsedSpace(),
                    vehicle->getCapacity(),
                    vehicle->getTradeProtection(),
                    vehicle->getSpeed()),
                "canShow": 1
            ]);
        }
    }

    Data[to_string(counter++)] = ([
        "name": "Cancel",
        "type": "exit",
        "description": "Cancel travel and return to the previous menu.",
        "canShow": 1
    ]);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void checkContractCompletion()
{
    object tradingDict = getService("trading");
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();

    mapping contracts = User->getActiveContracts();
    if (sizeof(contracts))
    {
        string *contractIds = m_indices(contracts);
        foreach(string id in contractIds)
        {
            mapping contract = contracts[id] + ([]);
            if (stringp(contract["destination"]) &&
                lower_case(contract["destination"]) ==
                    lower_case(Destination))
            {
                int delivered = tradingDict->deliverContractAtDestination(
                    User, id, Destination);
                if (delivered > 0)
                {
                    contracts = User->getActiveContracts();
                    if (member(contracts, id))
                    {
                        int progress = tradingDict->calculateContractProgress(
                            User, contracts[id]);
                        tell_object(User, configDict->decorate(
                            sprintf("You deliver %d units of '%s'. Contract "
                                "progress: %d%%.", delivered,
                                contract["description"], progress),
                            "success", "quests", colorConfig) + "\n");
                    }
                    else
                    {
                        tell_object(User, configDict->decorate(
                            sprintf("Contract '%s' completed! You earned "
                                "%d gold.", contract["description"],
                                to_int(contract["reward"])),
                            "success", "quests", colorConfig) + "\n");
                    }
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private int validateTravel()
{
    int ret = 1;
    string failure = 0;
    object *vehicles = ({});
    mapping blueprint = ([]);

    if (!objectp(User) || !stringp(Origin) || !sizeof(Origin) ||
        !stringp(Destination) || !sizeof(Destination) ||
        !mappingp(RouteInfo) || !stringp(RouteInfo["type"]) ||
        !intp(RouteInfo["days"]) || RouteInfo["days"] < 0 ||
        !intp(RouteInfo["danger"]) || RouteInfo["danger"] < 0 ||
        RouteInfo["danger"] > 100 || TravelCost < 0)
    {
        failure = "The travel request is no longer valid.";
    }

    if (!stringp(failure))
    {
        vehicles = User->getVehiclesAtLocation(Origin);
        if (User->getCurrentLocation() != Origin ||
            member(vehicles, SelectedVehicle) < 0)
        {
            failure = "The selected vehicle is no longer at the departure "
                "port.";
        }
        else if (getService("trading")->getTradingCash(User) < TravelCost)
        {
            failure = "You no longer have enough gold for this journey.";
        }
        else
        {
            blueprint = SelectedVehicle->getBlueprint();
            if (!mappingp(blueprint) ||
                blueprint["route type"] != RouteInfo["type"])
            {
                failure = "The selected vehicle cannot use this route.";
            }
        }
    }

    if (stringp(failure))
    {
        ret = 0;
        tell_object(User, configuration->decorate(failure, "failure",
            "selector", colorConfiguration));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int journeyArrivalIsDue()
{
    int ret = 1;
    mapping journey = getService("travel")->getPendingJourney(User);

    if (mappingp(journey) && member(journey, "arrival minute"))
    {
        object calendar = getService("environment");
        ret = objectp(calendar) &&
            calendar->worldMinute() >= journey["arrival minute"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string authoredDestinationAnchor()
{
    string ret = "";

    if (mappingp(RouteInfo) && member(RouteInfo, "destination anchor"))
    {
        if (stringp(RouteInfo["destination anchor"]))
        {
            ret = RouteInfo["destination anchor"];
        }
    }
    else
    {
        object tradingService = getService("trading");

        if (objectp(tradingService) &&
            function_exists("getAvailablePorts", tradingService))
        {
            object *ports = tradingService->getAvailablePorts();
            foreach (object port in ports)
            {
                if (objectp(port) &&
                    function_exists("getPortName", port) &&
                    function_exists("getPortAnchor", port) &&
                    lower_case(port->getPortName()) ==
                        lower_case(Destination) &&
                    stringp(port->getPortAnchor()) &&
                    sizeof(port->getPortAnchor()))
                {
                    ret = port->getPortAnchor();
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int moveToAuthoredDestination()
{
    int ret = 1;
    string anchor = authoredDestinationAnchor();

    if (sizeof(anchor))
    {
        object environmentService = getService("environment");
        object destinationEnvironment = objectp(environmentService) ?
            environmentService->getEnvironment(anchor) : 0;

        ret = objectp(destinationEnvironment) &&
            User->move(anchor, "arrive", 1);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void arriveAtDestination()
{
    object *vehicles = ({});
    int saved = 0;
    int validArrival = objectp(User) && objectp(SelectedVehicle) &&
        function_exists("getVehiclesAtLocation", User) &&
        User->getCurrentLocation() == Origin;

    if (validArrival)
    {
        vehicles = User->getVehiclesAtLocation(Origin);
        validArrival = member(vehicles, SelectedVehicle) >= 0 &&
            SelectedVehicle->getLocation() == Origin;
    }

    if (!journeyArrived && validArrival && !journeyArrivalIsDue())
    {
        mapping journey = getService("travel")->getPendingJourney(User);
        object calendar = getService("environment");
        int remainingDays = 1;
        if (mappingp(journey) && member(journey, "arrival minute") &&
            objectp(calendar))
        {
            int minutesRemaining =
                journey["arrival minute"] - calendar->worldMinute();
            remainingDays = (minutesRemaining + 1439) / 1440;
        }
        tell_object(User, configuration->decorate(
            sprintf("The shipment is still underway. Check back in about "
                "%d in-game day(s).", remainingDays),
            "description", "selector", colorConfiguration) + "\n");
    }
    else if (!journeyArrived && validArrival)
    {
        if (moveToAuthoredDestination())
        {
            object configDict = getService("configuration");
            string colorConfig = User->colorConfiguration();

            SelectedVehicle->setLocation(Destination);
            User->setCurrentLocation(Destination);
            journeyArrived = 1;
            tell_object(User, configDict->decorate(
                sprintf("After %d days of travel, you arrive at %s.",
                    RouteInfo["days"], capitalize(Destination)),
                "success", "quests", colorConfig) + "\n");
            checkContractCompletion();
            saved = getService("travel")->completeJourney(User, JourneyId, 1);
            if (saved <= 0)
            {
                tell_object(User, "Arrival occurred, but the journey record "
                    "could not be saved.\n");
            }
        }
        else
        {
            tell_object(User, configuration->decorate(
                "You cannot enter the destination port right now. "
                "The journey remains pending.",
                "failure", "selector", colorConfiguration) + "\n");
        }
    }
    else if (!journeyArrived && objectp(User))
    {
        tell_object(User, configuration->decorate(
            "The journey could not be completed because the departure "
            "state changed.",
            "failure", "selector", colorConfiguration) + "\n");
    }
}

/////////////////////////////////////////////////////////////////////////////

/////////////////////////////////////////////////////////////////////////////
private nomask int resumePendingJourney()
{
    int ret = 1;
    int saved = 0;
    int encounterApplied = 1;
    SelectedVehicle = getService("travel")->getJourneyVehicle(User,
        JourneyId);

    if (objectp(SelectedVehicle) &&
        PendingJourney["status"] == "event resolved" &&
        member(PendingJourney, "encounter result"))
    {
        encounterApplied = getService("travel")->applyJourneyEncounterResult(
            User, JourneyId);
        PendingJourney = getService("travel")->getPendingJourney(User);
    }

    if (!objectp(SelectedVehicle))
    {
        tell_object(User, configuration->decorate(
            "The saved journey cannot be resumed because its vehicle is "
            "missing.",
            "failure", "selector", colorConfiguration) + "\n");
    }
    else if (encounterApplied <= 0)
    {
        tell_object(User, configuration->decorate(
            "The saved encounter result could not be applied yet. "
            "The journey remains pending.",
            "failure", "selector", colorConfiguration) + "\n");
    }
    else if (PendingJourney["status"] == "encounter")
    {
        SubselectorObj = clone_object(
            "/lib/modules/domains/trading/selectors/travelEventSelector.c");
        SubselectorObj->setVehicle(SelectedVehicle);
        SubselectorObj->setRouteInfo(RouteInfo);
        SubselectorObj->setDestination(Destination);
        SubselectorObj->setJourneyId(JourneyId);
        SubselectorObj->setJourneyEncounterProgress(PendingJourney);
        SubselectorObj->setJourneyEventData(PendingJourney["event data"]);
        move_object(SubselectorObj, User);
        SubselectorObj->registerEvent(this_object());
        SubselectorObj->initiateSelector(User);
        ret = -1;
    }
    else if (PendingJourney["status"] == "event resolved" &&
        PendingJourney["continues"] == 0)
    {
        tell_object(User, configuration->decorate(
            "The journey ends before reaching its destination.",
            "failure", "selector", colorConfiguration) + "\n");
        saved = getService("travel")->completeJourney(User, JourneyId, 0);
        if (saved <= 0)
        {
            tell_object(User, "The failed journey could not be saved.\n");
        }
    }
    else if (PendingJourney["status"] == "departed" ||
        PendingJourney["status"] == "ready" ||
        PendingJourney["status"] == "event resolved")
    {
        arriveAtDestination();
    }
    else
    {
        tell_object(User, configuration->decorate(
            "The saved journey has an invalid state and cannot be resumed.",
            "failure", "selector", colorConfiguration) + "\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int executeTravel()
{
    int ret = 0;
    int loadedFromWarehouse = 0;
    int shipmentLoaded = 1;
    int journeyStarted = 0;
    object configDict = getService("configuration");
    string colorConfig = User->colorConfiguration();
    int dangerRoll = random(100);
    int hasEncounter = dangerRoll < RouteInfo["danger"];
    object eventSelector = 0;
    mapping eventData = ([]);
    JourneyId = sprintf("journey-%d-%d", time(), random(1000000000));
    User->initializeTrader();

    if (hasEncounter)
    {
        eventSelector = clone_object(
            "/lib/modules/domains/trading/selectors/travelEventSelector.c");
        eventSelector->setVehicle(SelectedVehicle);
        eventSelector->setEncounterUser(User);
        eventSelector->setRouteInfo(RouteInfo);
        eventSelector->setDestination(Destination);
        if (stringp(eventForTesting))
        {
            eventSelector->setEventTypeForTesting(eventForTesting);
        }
        eventSelector->setEncounterRollsForTesting(
            encounterRollOverrides);
        eventData = eventSelector->getJourneyEventData();
    }

    if (sizeof(HaulingPolicy) &&
        HaulingPolicy["source"] == "warehouse")
    {
        shipmentLoaded = getService("warehouse")->
            transferWarehouseToVehicle(User, HaulingPolicy["item"],
                HaulingPolicy["max batch"],
                HaulingPolicy["warehouse location"], SelectedVehicle);
        loadedFromWarehouse = shipmentLoaded;
    }

    if (shipmentLoaded)
    {
        journeyStarted = sizeof(HaulingPolicy) ?
            getService("travel")->beginHaulingJourney(User, JourneyId, Origin,
            Destination, RouteInfo, TravelCost, SelectedVehicle, eventData,
            HaulingPolicy) :
            getService("travel")->beginJourney(User, JourneyId, Origin,
                Destination, RouteInfo, TravelCost, SelectedVehicle,
                eventData);
    }

    if (!shipmentLoaded || !journeyStarted)
    {
        if (objectp(eventSelector))
        {
            destruct(eventSelector);
        }
        if (!shipmentLoaded)
        {
            tell_object(User, configuration->decorate(
                "The warehouse stock, lease or vehicle capacity changed. "
                "The shipment was not loaded and the journey was not "
                "started.",
                "failure", "selector", colorConfiguration) + "\n");
        }
        else
        {
            int restored = 1;
            if (loadedFromWarehouse)
            {
                restored = getService("warehouse")->
                    transferVehicleToWarehouse(User, HaulingPolicy["item"],
                        HaulingPolicy["max batch"],
                        HaulingPolicy["warehouse location"],
                        SelectedVehicle);
            }
            tell_object(User, configuration->decorate(
                restored ?
                    "The journey could not be started; your cash and "
                        "vehicle cargo were not changed." :
                    "The journey could not be started, and the loaded "
                        "shipment could not be returned to its warehouse. "
                        "Contact an administrator before changing cargo.",
                "failure", "selector", colorConfiguration) + "\n");
        }
    }
    else
    {
        AllowAbort = 0;
        tell_object(User, configDict->decorate(
            sprintf("You depart %s bound for %s. The %s route stretches "
                "ahead...", capitalize(Origin),
                capitalize(Destination), RouteInfo["type"]),
            "description", "selector", colorConfig) + "\n");

        if (hasEncounter)
        {
            SubselectorObj = eventSelector;
            SubselectorObj->setJourneyId(JourneyId);
            SubselectorObj->setJourneyEventData(eventData);
            move_object(SubselectorObj, User);
            SubselectorObj->registerEvent(this_object());
            SubselectorObj->initiateSelector(User);
            ret = 1;
        }
        else
        {
            arriveAtDestination();
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User)
    {
        string type = Data[selection]["type"];
        ret = (type == "exit");

        if (!ret && Data[selection]["canShow"])
        {
            switch(type)
            {
                case "confirm":
                {
                    if (validateTravel())
                    {
                        ret = executeTravel() ? -1 : 1;
                    }
                    break;
                }
                case "resume":
                {
                    ret = resumePendingJourney();
                    break;
                }
                case "select vehicle":
                {
                    SelectedVehicle = Data[selection]["vehicle"];
                    HaulingPolicy = ([]);
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    break;
                }
                case "select hauling item":
                {
                    HaulingPolicy = ([
                        "item": Data[selection]["item"],
                        "max batch": Data[selection]["quantity"],
                        "reserve floor": 0,
                        "minimum sell price":
                            Data[selection]["minimum sell price"],
                        "allow partial fill": 1,
                        "failure policy": "pause"
                    ]);
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    break;
                }
                case "select warehouse hauling item":
                {
                    HaulingPolicy = ([
                        "item": Data[selection]["item"],
                        "max batch": Data[selection]["quantity"],
                        "reserve floor": Data[selection]["reserve floor"],
                        "minimum sell price":
                            Data[selection]["minimum sell price"],
                        "allow partial fill": 1,
                        "failure policy": "pause",
                        "source": "warehouse",
                        "warehouse location": Origin
                    ]);
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    break;
                }
                case "clear hauling item":
                {
                    HaulingPolicy = ([]);
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    break;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void onSelectorCompleted(object caller)
{
    int saved = 0;
    if (objectp(caller) &&
        function_exists("journeyContinues", caller))
    {
        if (caller->journeyContinues())
        {
            arriveAtDestination();
        }
        else
        {
            if (objectp(User))
            {
                tell_object(User, configuration->decorate(
                    "The journey ends before reaching its destination.",
                    "failure", "selector", colorConfiguration) + "\n");
                saved = getService("travel")->completeJourney(User, JourneyId,
                    0);
                if (saved <= 0)
                {
                    tell_object(User, "The failed journey could not be "
                        "saved.\n");
                }
            }
        }
    }
    else if (objectp(User))
    {
        tell_object(User, configuration->decorate(
            "The journey event could not be resolved; you remain at the "
            "departure port.",
            "failure", "selector", colorConfiguration) + "\n");
    }
    if (objectp(caller))
    {
        caller->cleanUp();
    }
    SubselectorObj = 0;
    notifySynchronous("onSelectorCompleted");
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay()
{
    return objectp(SubselectorObj);
}

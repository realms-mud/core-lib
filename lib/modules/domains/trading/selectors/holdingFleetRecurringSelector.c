//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private string Phase = "destination";
private string Destination;
private int IntervalDays;
private string *VehicleQueue = ({});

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
    Phase = "destination";
    Destination = "";
    IntervalDays = 0;
    VehicleQueue = ({});
    Description = "Recurring Shipment";
    Type = "Holding Fleet Recurring Shipment";
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
private string vehicleName(object vehicle)
{
    string ret = objectp(vehicle) ? vehicle->query("name") : 0;
    if (!stringp(ret) || !sizeof(ret))
    {
        ret = objectp(vehicle) ?
            capitalize(vehicle->query("vehicle type")) : "Vehicle";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void addCancelOption(int counter)
{
    Data[to_string(counter)] = ([
        "name": "Cancel Recurring Shipment",
        "type": "cancel",
        "description": "Return to the fleet menu without creating an order.",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private void setupDestinationChoices()
{
    object dispatch = getService("holdingFleetDispatch");
    mapping destinations = ([]);
    object *vehicles = User->getVehiclesAtLocation(Location);

    Description = "Choose a destination for a finite, preloaded shipment "
        "batch.";
    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle) && sizeof(vehicle->getCargo()))
        {
            string vehicleId = User->getTraderVehicleId(vehicle);
            mapping routes =
                dispatch->getAvailableHoldingFleetDispatchRoutes(User,
                    vehicleId);
            foreach (string destination in m_indices(routes))
            {
                destinations[destination] = 1;
            }
        }
    }

    int counter = 1;
    foreach (string destination in sort_array(m_indices(destinations),
        (: $1 < $2 :)))
    {
        Data[to_string(counter++)] = ([
            "name": "Ship to " + destination,
            "type": "destination",
            "destination": destination,
            "description": sprintf("Use the existing authored route to %s.",
                destination),
            "canShow": 1
        ]);
    }
    addCancelOption(counter);
}

/////////////////////////////////////////////////////////////////////////////
private void setupIntervalChoices()
{
    Description = sprintf("Choose the interval between dispatches to %s. "
        "Each run waits for the previous delivery to be claimed.",
        Destination);

    int counter = 1;
    foreach (int days in ({ 1, 3, 7, 14, 30 }))
    {
        Data[to_string(counter++)] = ([
            "name": sprintf("Every %d in-game day%s", days,
                days == 1 ? "" : "s"),
            "type": "interval",
            "days": days,
            "description": sprintf("Schedule one queued vehicle every %d "
                "in-game day%s.", days, days == 1 ? "" : "s"),
            "canShow": 1
        ]);
    }
    addCancelOption(counter);
}

/////////////////////////////////////////////////////////////////////////////
private void setupVehicleQueueChoices()
{
    object dispatch = getService("holdingFleetDispatch");
    object *vehicles = User->getVehiclesAtLocation(Location);
    int counter = 1;
    int selected = 0;

    Description = sprintf("Select at least two already-loaded vehicles "
        "for %s, in the order they will depart. They stay based at %s "
        "until their own dispatch; no return or automatic loading occurs. "
        "Interval: %d in-game day%s.",
        Destination, Location, IntervalDays,
        IntervalDays == 1 ? "" : "s");

    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle) && sizeof(vehicle->getCargo()))
        {
            string vehicleId = User->getTraderVehicleId(vehicle);
            mapping routes =
                dispatch->getAvailableHoldingFleetDispatchRoutes(User,
                    vehicleId);
            if (member(routes, Destination))
            {
                int queued = member(VehicleQueue, vehicleId) >= 0;
                string label = vehicleName(vehicle);
                Data[to_string(counter++)] = ([
                    "name": sprintf("%s %s", queued ? "Remove" : "Queue",
                        label),
                    "type": "toggle vehicle",
                    "vehicle id": vehicleId,
                    "description": queued ?
                        "Remove this vehicle from the departure queue." :
                        sprintf("Add as departure %d.",
                            sizeof(VehicleQueue) + 1),
                    "canShow": 1
                ]);
            }
        }
    }

    selected = sizeof(VehicleQueue);
    if (selected >= 2)
    {
        Data[to_string(counter++)] = ([
            "name": sprintf("Create %d-vehicle recurring batch", selected),
            "type": "create",
            "description": "Save this owner-opted-in finite queue.",
            "canShow": 1
        ]);
    }
    addCancelOption(counter);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    if (Phase == "destination")
    {
        setupDestinationChoices();
    }
    else if (Phase == "interval")
    {
        setupIntervalChoices();
    }
    else if (Phase == "queue")
    {
        setupVehicleQueueChoices();
    }
}

/////////////////////////////////////////////////////////////////////////////
private void toggleQueuedVehicle(string vehicleId)
{
    int index = member(VehicleQueue, vehicleId);
    if (index >= 0)
    {
        string *nextQueue = ({});
        for (int current = 0; current < sizeof(VehicleQueue); current++)
        {
            if (current != index)
            {
                nextQueue += ({ VehicleQueue[current] });
            }
        }
        VehicleQueue = nextQueue;
    }
    else if (sizeof(VehicleQueue) < 16)
    {
        VehicleQueue += ({ vehicleId });
    }
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User && selection == "abort")
    {
        ret = 1;
    }
    else if (User && member(Data, selection) && Data[selection]["canShow"])
    {
        string type = Data[selection]["type"];
        if (type == "cancel")
        {
            ret = 1;
        }
        else if (type == "destination")
        {
            Destination = Data[selection]["destination"];
            Phase = "interval";
            setUpUserForSelection();
        }
        else if (type == "interval")
        {
            IntervalDays = Data[selection]["days"];
            Phase = "queue";
            setUpUserForSelection();
        }
        else if (type == "toggle vehicle")
        {
            toggleQueuedVehicle(Data[selection]["vehicle id"]);
            setUpUserForSelection();
        }
        else if (type == "create")
        {
            string orderId = sprintf("holding-recurring-%d-%d",
                time(), random(1000000000));
            mapping result = getService("holdingFleetDispatch")->
                createHoldingFleetRecurringOrder(User, orderId,
                    Destination, IntervalDays, VehicleQueue);
            tell_object(User, result["success"] ?
                sprintf("Recurring shipment %s is active. Its first "
                    "dispatch is scheduled after %d in-game day%s.\n",
                    orderId, IntervalDays,
                    IntervalDays == 1 ? "" : "s") :
                sprintf("Recurring shipment could not be created: %s\n",
                    result["reason"]));
            ret = result["success"] ? 1 : -1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice)
{
    string displayType = Data[choice]["canShow"] ?
        "choice enabled" : "choice disabled";
    return sprintf("%s[%s]%s - %s%s",
        (NumColumns < 3) ? "    " : "",
        configuration->decorate("%s", "number", "selector",
            colorConfiguration),
        padSelectionDisplay(choice),
        configuration->decorate("%-30s", displayType, "selector",
            colorConfiguration),
        displayDetails(choice));
}

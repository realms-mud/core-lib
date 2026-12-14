//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string itemPath;
private string Location;
private int maxQuantity;
private object vehicle;
private int awaitingCustomQuantity = 0;
private int awaitingConfirmation = 0;
private int pendingQuantity = 0;

/////////////////////////////////////////////////////////////////////////////
private nomask string cargoItemName(string item)
{
    string ret = item;
    object itemObj = 0;
    mixed failure;
    if (stringp(item) && sizeof(item) && item[0] == '/')
    {
        failure = catch(itemObj = load_object(item); nolog);
    }
    if (!failure && objectp(itemObj))
    {
        ret = itemObj->query("name") || item;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public void setItem(string item)
{
    itemPath = item;
}

/////////////////////////////////////////////////////////////////////////////
public void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
public void setMaxQuantity(int max)
{
    maxQuantity = max;
}

/////////////////////////////////////////////////////////////////////////////
public void setVehicle(object v)
{
    vehicle = v;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 1;
    AllowAbort = 1;
    HasDescription = 0;
    SuppressColon = 1;
    Data = ([]);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    int counter = 1;
    int found = 0;
    object *vehicles = objectp(User) ?
        User->getVehiclesAtLocation(Location) : ({});
    if (pointerp(vehicles) && sizeof(vehicles))
    {
        foreach (object v in vehicles)
        {
            if (objectp(v))
            {
                mapping cargo = v->getCargo();
                foreach (string item in m_indices(cargo))
                {
                    int qty = v->getCargoQuantity(item);
                    if (qty > 0 && (!stringp(itemPath) ||
                        itemPath == item))
                    {
                        string itemName = cargoItemName(item);
                        string vName = v->query("name") ?
                            v->query("name") :
                            v->query("vehicle type");
                        Data[to_string(counter++)] = ([
                            "name": sprintf("%s x%d from %s", itemName,
                                qty, vName),
                            "type": "cargo",
                            "vehicle": v,
                            "item": item,
                            "quantity": qty,
                            "description": sprintf(
                                "Select cargo to discard from %s.", vName),
                            "canShow": 1
                        ]);
                        found = 1;
                    }
                }
            }
        }
    }

    if (!found)
    {
        Data[to_string(counter++)] = ([
            "name": "No Cargo Available",
            "type": "empty",
            "description": "No local vehicle cargo is available to discard.",
            "canShow": 1
        ]);
    }
    Data[to_string(counter++)] = ([
        "name": "Cancel",
        "type": "exit",
        "description": "Cancel dropping cargo.",
        "canShow": 1
    ]);
    Description = "Select local vehicle cargo to permanently discard.";
    Type = "Discard Cargo";
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User)
    {
        if (awaitingConfirmation && member(Data, selection))
        {
            string type = Data[selection]["type"];
            if (type == "confirm")
            {
                object service = getService("vehicleManagement");
                ret = 1;
                if (objectp(service) &&
                    service->discardVehicleCargo(User, vehicle, Location,
                        itemPath, pendingQuantity))
                {
                    string itemName = cargoItemName(itemPath);
                    string vehicleName = vehicle->query("name") ||
                        vehicle->query("vehicle type");
                    tell_object(User, sprintf("You permanently discarded %d "
                        "%s from %s.\n", pendingQuantity, itemName,
                        vehicleName));
                }
                else
                {
                    tell_object(User, "Cargo was not discarded. The vehicle "
                        "or cargo may have changed, or saving failed. "
                        "Reconnect before retrying if the save outcome is "
                        "uncertain.\n");
                }
            }
            else if (type == "cancel")
            {
                awaitingConfirmation = 0;
                pendingQuantity = 0;
                tell_object(User, "Cargo discard cancelled.\n");
                setUpUserForSelection();
                tell_object(User, displayMessage());
            }
        }
        else if (awaitingCustomQuantity)
        {
            int quantity = to_int(selection);
            if (objectp(vehicle) && quantity >= 1 && quantity <= maxQuantity)
            {
                awaitingCustomQuantity = 0;
                awaitingConfirmation = 1;
                pendingQuantity = quantity;
                Data = ([
                    "1": ([
                        "name": "Confirm Permanent Discard",
                        "type": "confirm",
                        "description": "Permanently remove this cargo.",
                        "canShow": 1
                    ]),
                    "2": ([
                        "name": "Cancel",
                        "type": "cancel",
                        "description": "Keep the cargo.",
                        "canShow": 1
                    ])
                ]);
                Description = sprintf("Permanently discard %d unit%s of "
                    "%s from %s? This cannot be undone.", quantity,
                    quantity == 1 ? "" : "s", cargoItemName(itemPath),
                    vehicle->query("name") ||
                        vehicle->query("vehicle type"));
                tell_object(User, displayMessage());
            }
            else
            {
                tell_object(User, "Invalid quantity.\n");
                tell_object(User, displayMessage());
            }
        }
        else if (member(Data, selection))
        {
            string type = Data[selection]["type"];
            if (type == "exit")
            {
                tell_object(User, "Drop Cargo has been exited.\n");
                ret = 1;
            }
            else if (type == "cargo")
            {
                vehicle = Data[selection]["vehicle"];
                itemPath = Data[selection]["item"];
                maxQuantity = Data[selection]["quantity"];
                string itemName = cargoItemName(itemPath);
                tell_object(User, sprintf("How many %s would you like to "
                    "discard from %s? (1-%d):\n", itemName,
                    vehicle->query("name") ||
                        vehicle->query("vehicle type"),
                    maxQuantity));
                awaitingCustomQuantity = 1;
                ret = -1;
            }
            else if (type == "empty")
            {
                tell_object(User, "No local vehicle cargo is available.\n");
                ret = 1;
            }
        }
        else
        {
            tell_object(User, displayMessage());
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay()
{
    return awaitingCustomQuantity;
}

/////////////////////////////////////////////////////////////////////////////
protected int handleSpecialSelection()
{
    return awaitingCustomQuantity;
}

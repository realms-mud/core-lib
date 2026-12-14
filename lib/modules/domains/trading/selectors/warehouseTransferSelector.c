//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object Port;
private string phase = "direction";
private string direction;
private object selectedVehicle;
private string selectedItem;
private int maximumQuantity;
private int awaitingCustomQuantity;

/////////////////////////////////////////////////////////////////////////////
public nomask void setPort(object port)
{
    Port = port;
}

/////////////////////////////////////////////////////////////////////////////
private string portName()
{
    string result = "";
    if (objectp(Port))
    {
        string name = Port->getPortName();
        if (stringp(name))
        {
            result = name;
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private mapping warehouseSnapshot()
{
    mapping result = ([]);
    if (User && sizeof(portName()))
    {
        result = User->getWarehouse(portName());
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private int warehouseUsedSpace(mapping warehouse)
{
    int used = 0;
    if (mappingp(warehouse) && mappingp(warehouse["inventory"]))
    {
        foreach (string item in m_indices(warehouse["inventory"]))
        {
            if (intp(warehouse["inventory"][item]) &&
                warehouse["inventory"][item] > 0)
            {
                used += warehouse["inventory"][item];
            }
        }
    }
    return used;
}

/////////////////////////////////////////////////////////////////////////////
private int hasWarehouseStock(mapping warehouse)
{
    int result = 0;
    if (mappingp(warehouse) && mappingp(warehouse["inventory"]))
    {
        foreach (string item in m_indices(warehouse["inventory"]))
        {
            if (intp(warehouse["inventory"][item]) &&
                warehouse["inventory"][item] > 0)
            {
                result = 1;
            }
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private int hasVehicleCargo(object vehicle)
{
    int result = 0;
    if (objectp(vehicle))
    {
        mapping cargo = vehicle->getCargo();
        foreach (string item in m_indices(cargo))
        {
            if (intp(cargo[item]) && cargo[item] > 0)
            {
                result = 1;
            }
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private int canLoad(mapping warehouse, object *vehicles)
{
    int result = 0;
    if (hasWarehouseStock(warehouse))
    {
        foreach (object vehicle in vehicles)
        {
            if (objectp(vehicle) && vehicle->getFreeSpace() > 0)
            {
                result = 1;
            }
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private int canUnload(mapping warehouse, object *vehicles)
{
    int result = 0;
    int space = warehouse["capacity"] - warehouseUsedSpace(warehouse);
    if (space > 0)
    {
        foreach (object vehicle in vehicles)
        {
            if (hasVehicleCargo(vehicle))
            {
                result = 1;
            }
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private string vehicleName(object vehicle, int index)
{
    string name = objectp(vehicle) ? vehicle->query("name") : 0;
    if (!stringp(name) || !sizeof(name))
    {
        name = objectp(vehicle) ? vehicle->query("vehicle type") : "Vehicle";
    }
    return sprintf("%s (%d)", name, index);
}

/////////////////////////////////////////////////////////////////////////////
private void addCancelOption(int counter)
{
    Data[to_string(counter)] = ([
        "name": "Cancel Transfer",
        "type": "cancel",
        "description": "Return to warehouse management.",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private void setupDirectionChoices()
{
    mapping warehouse = warehouseSnapshot();
    mapping lease = getService("warehouse")->getWarehouseLeaseStatus(User,
        portName());
    object *vehicles = User->getVehiclesAtLocation(portName());
    int canLoadCargo = lease["active"] && canLoad(warehouse, vehicles);
    int canUnloadCargo = lease["active"] &&
        canUnload(warehouse, vehicles);

    Description = sprintf("Choose a local warehouse transfer at %s.",
        portName());
    if (!lease["active"])
    {
        Description += " Renew the warehouse lease before transferring.";
    }
    Data["1"] = ([
        "name": "Load Warehouse Cargo into a Vehicle",
        "type": "load",
        "description": "Move stored units into a vehicle at this port.",
        "canShow": canLoadCargo
    ]);
    Data["2"] = ([
        "name": "Unload Vehicle Cargo into the Warehouse",
        "type": "unload",
        "description": "Move vehicle units into this port's warehouse.",
        "canShow": canUnloadCargo
    ]);
    addCancelOption(3);
}

/////////////////////////////////////////////////////////////////////////////
private void setupVehicleChoices()
{
    mapping warehouse = warehouseSnapshot();
    object *vehicles = User->getVehiclesAtLocation(portName());
    int counter = 1;
    int vehicleNumber = 1;

    Description = (direction == "load") ?
        "Select the local vehicle to receive warehouse cargo." :
        "Select the local vehicle from which to unload cargo.";

    foreach (object vehicle in vehicles)
    {
        int eligible = (direction == "load") ?
            (objectp(vehicle) && vehicle->getFreeSpace() > 0) :
            hasVehicleCargo(vehicle);
        if (eligible)
        {
            string label = vehicleName(vehicle, vehicleNumber);
            Data[to_string(counter++)] = ([
                "name": label,
                "type": "vehicle",
                "vehicle": vehicle,
                "description": sprintf("Transfer cargo using %s.", label),
                "canShow": 1
            ]);
        }
        vehicleNumber++;
    }
    addCancelOption(counter);
}

/////////////////////////////////////////////////////////////////////////////
private void setupItemChoices()
{
    mapping warehouse = warehouseSnapshot();
    mapping cargo = selectedVehicle->getCargo();
    mapping inventory = warehouse["inventory"];
    int space = warehouse["capacity"] - warehouseUsedSpace(warehouse);
    int counter = 1;

    Description = (direction == "load") ?
        "Select the warehouse item to load." :
        "Select the vehicle cargo to store.";

    string *items = (direction == "load") ?
        m_indices(inventory) : m_indices(cargo);
    foreach (string item in items)
    {
        int available = (direction == "load") ?
            inventory[item] : cargo[item];
        if (intp(available) && available > 0)
        {
            int maxQuantity = (direction == "load") ?
                selectedVehicle->getFreeSpace() : space;
            if (available < maxQuantity)
            {
                maxQuantity = available;
            }
            if (maxQuantity > 0)
            {
                Data[to_string(counter++)] = ([
                    "name": item,
                    "type": "item",
                    "item": item,
                    "maxQuantity": maxQuantity,
                    "description": sprintf("Transfer up to %d units.",
                        maxQuantity),
                    "canShow": 1
                ]);
            }
        }
    }
    addCancelOption(counter);
}

/////////////////////////////////////////////////////////////////////////////
private void setupQuantityChoices()
{
    int counter = 1;
    int *quantities = ({ 1, 5, 10, 25, 50, 100, maximumQuantity });
    quantities = sort_array(m_indices(mkmapping(quantities)),
        (: $1 > $2 :));

    Description = sprintf("Select a quantity of %s (1-%d).", selectedItem,
        maximumQuantity);
    foreach (int quantity in quantities)
    {
        if (quantity > 0 && quantity <= maximumQuantity)
        {
            Data[to_string(counter++)] = ([
                "name": sprintf("%d unit%s", quantity,
                    quantity == 1 ? "" : "s"),
                "type": "quantity",
                "quantity": quantity,
                "description": sprintf("Transfer %d units.", quantity),
                "canShow": 1
            ]);
        }
    }
    Data[to_string(counter++)] = ([
        "name": "Custom Quantity",
        "type": "custom",
        "description": sprintf("Enter a quantity from 1 to %d.",
            maximumQuantity),
        "canShow": 1
    ]);
    addCancelOption(counter);
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    if (phase == "direction")
    {
        setupDirectionChoices();
    }
    else if (phase == "vehicle")
    {
        setupVehicleChoices();
    }
    else if (phase == "item")
    {
        setupItemChoices();
    }
    else if (phase == "quantity")
    {
        setupQuantityChoices();
    }
}

/////////////////////////////////////////////////////////////////////////////
private int completeTransfer(int quantity)
{
    int result = 0;
    object service = getService("warehouse");
    string source = direction == "load" ? "the warehouse" :
        vehicleName(selectedVehicle, 1);
    string destination = direction == "load" ?
        vehicleName(selectedVehicle, 1) : "the warehouse";

    if (direction == "load")
    {
        result = service->transferWarehouseToVehicle(User, selectedItem,
            quantity, portName(), selectedVehicle);
    }
    else if (direction == "unload")
    {
        result = service->transferVehicleToWarehouse(User, selectedItem,
            quantity, portName(), selectedVehicle);
    }

    if (result)
    {
        tell_object(User, configuration->decorate(
            sprintf("Transferred %d units of %s from %s to %s.",
                quantity, selectedItem, source, destination),
            "success", "quests", User->colorConfiguration()));
        string eventName = direction == "unload" ?
            "onWarehouseStockStored" : "onWarehouseStockLoaded";
        catch(User->notifyCustomEvent(eventName); nolog);
    }
    else
    {
        tell_object(User, configuration->decorate(
            "The transfer could not be completed; no stock was moved.",
            "failure", "selector", User->colorConfiguration()));
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Warehouse Transfer";
    Type = "Warehouse Transfer";
    Data = ([]);
    phase = "direction";
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User)
    {
        if (awaitingCustomQuantity)
        {
            awaitingCustomQuantity = 0;
            int quantity = to_int(selection);
            int isInteger = sizeof(regexp(({ selection }), "^[0-9]+$"));
            if (isInteger && quantity > 0 && quantity <= maximumQuantity)
            {
                ret = completeTransfer(quantity) ? 1 : -1;
            }
            else
            {
                tell_object(User, configuration->decorate(
                    sprintf("Enter a whole number from 1 to %d.",
                        maximumQuantity),
                    "failure", "selector", User->colorConfiguration()));
            }
        }
        else if (member(Data, selection) && Data[selection]["canShow"])
        {
            string type = Data[selection]["type"];
            if (type == "cancel")
            {
                ret = 1;
            }
            else if (type == "load" || type == "unload")
            {
                direction = type;
                phase = "vehicle";
                setUpUserForSelection();
            }
            else if (type == "vehicle")
            {
                selectedVehicle = Data[selection]["vehicle"];
                phase = "item";
                setUpUserForSelection();
            }
            else if (type == "item")
            {
                selectedItem = Data[selection]["item"];
                maximumQuantity = Data[selection]["maxQuantity"];
                phase = "quantity";
                setUpUserForSelection();
            }
            else if (type == "quantity")
            {
                ret = completeTransfer(Data[selection]["quantity"]) ? 1 : -1;
            }
            else if (type == "custom")
            {
                awaitingCustomQuantity = 1;
                tell_object(User, configuration->decorate(
                    sprintf("Enter quantity (1-%d): ", maximumQuantity),
                    "instructions", "selector", User->colorConfiguration()));
            }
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

/////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice)
{
    string displayType = Data[choice]["canShow"] ?
        "choice enabled" : "choice disabled";
    string colorConfig = User->colorConfiguration();

    return sprintf("%s[%s]%s - %s%s",
        (NumColumns < 3) ? "    " : "",
        configuration->decorate("%s", "number", "selector", colorConfig),
        padSelectionDisplay(choice),
        configuration->decorate("%-34s", displayType, "selector",
            colorConfig),
        displayDetails(choice));
}

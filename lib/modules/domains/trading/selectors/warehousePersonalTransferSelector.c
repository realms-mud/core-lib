//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object Port;
private string direction;
private string selectedItem;
private string lastTransferSignature;
private string lastTransferRequestId;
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
private mapping withdrawableWarehouseItems(mapping warehouse)
{
    mapping result = ([]);
    object service = getService("warehouse");
    if (mappingp(warehouse) && mappingp(warehouse["inventory"]))
    {
        foreach (string item in m_indices(warehouse["inventory"]))
        {
            if (service->isRegisteredWarehouseCommodity(User, item) &&
                intp(warehouse["inventory"][item]) &&
                warehouse["inventory"][item] > 0)
            {
                result[item] = warehouse["inventory"][item];
            }
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private int hasItems(mapping items)
{
    int result = 0;
    if (mappingp(items))
    {
        foreach (string item in m_indices(items))
        {
            if (intp(items[item]) && items[item] > 0)
            {
                result = 1;
            }
        }
    }
    return result;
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
    mapping personalItems = getService("warehouse")->
        getPersonalWarehouseInventory(User);
    mapping warehouseItems = withdrawableWarehouseItems(warehouse);
    int space = warehouse["capacity"] - warehouseUsedSpace(warehouse);

    Description = sprintf(
        "Choose a personal inventory transfer at %s.", portName());
    if (!lease["active"])
    {
        Description += " Renew the warehouse lease before transferring.";
    }
    Data["1"] = ([
        "name": "Deposit Personal Inventory into Warehouse",
        "type": "deposit",
        "description": "Store eligible commodity stacks in this warehouse.",
        "canShow": lease["active"] && hasItems(personalItems) &&
            space > 0
    ]);
    Data["2"] = ([
        "name": "Withdraw Warehouse Items to Personal Inventory",
        "type": "withdraw",
        "description": "Move stored commodities into your inventory.",
        "canShow": lease["active"] && hasItems(warehouseItems)
    ]);
    addCancelOption(3);
}

/////////////////////////////////////////////////////////////////////////////
private void setupPendingTransferChoice(mapping pending)
{
    int reconnectRequired =
        function_exists("personalWarehouseTransferNeedsReconnect", User) &&
        User->personalWarehouseTransferNeedsReconnect();
    direction = pending["direction"];
    selectedItem = pending["item"];
    maximumQuantity = pending["quantity"];
    Description = sprintf("A pending %s of %d unit%s of %s at %s needs "
        "resolution.", direction, maximumQuantity,
        maximumQuantity == 1 ? "" : "s", selectedItem, pending["location"]);
    Data["1"] = ([
        "name": "Retry Pending Transfer",
        "type": "resume pending",
        "description": "Retry this exact operation without moving stock "
            "twice.",
        "canShow": !reconnectRequired
    ]);
    addCancelOption(2);
}

/////////////////////////////////////////////////////////////////////////////
private void setupItemChoices()
{
    mapping warehouse = warehouseSnapshot();
    mapping items = (direction == "deposit") ?
        getService("warehouse")->getPersonalWarehouseInventory(User) :
        withdrawableWarehouseItems(warehouse);
    int space = warehouse["capacity"] - warehouseUsedSpace(warehouse);
    int counter = 1;

    Description = (direction == "deposit") ?
        "Select a personal inventory commodity to deposit." :
        "Select a warehouse commodity to withdraw.";

    foreach (string item in m_indices(items))
    {
        int available = items[item];
        int maxQuantity = available;
        if (direction == "deposit" && space < maxQuantity)
        {
            maxQuantity = space;
        }
        if (intp(available) && available > 0 && maxQuantity > 0)
        {
            object itemObject = load_object(item);
            string itemName = itemObject ?
                itemObject->query("name") : item;
            Data[to_string(counter++)] = ([
                "name": itemName,
                "type": "item",
                "item": item,
                "maxQuantity": maxQuantity,
                "description": sprintf("Transfer up to %d units of %s.",
                    maxQuantity, itemName),
                "canShow": 1
            ]);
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
    mapping pending = User->getPendingPersonalWarehouseTransfer();
    if (mappingp(pending) && sizeof(pending))
    {
        setupPendingTransferChoice(pending);
    }
    else if (direction == "deposit" || direction == "withdraw")
    {
        if (sizeof(selectedItem))
        {
            setupQuantityChoices();
        }
        else
        {
            setupItemChoices();
        }
    }
    else
    {
        setupDirectionChoices();
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask varargs int completeTransfer(int quantity, string requestId,
    string transferLocation)
{
    int result = 0;
    string useRequestId = requestId;
    string useLocation = stringp(transferLocation) &&
        sizeof(transferLocation) ? transferLocation : portName();
    if (!stringp(useRequestId) || !sizeof(useRequestId))
    {
        string signature = sprintf("%s:%s:%d:%s", direction, selectedItem,
            quantity, useLocation);
        if (signature != lastTransferSignature)
        {
            lastTransferSignature = signature;
            lastTransferRequestId = sprintf("warehouse-%d-%d", time(),
                random(1000000000));
        }
        useRequestId = lastTransferRequestId;
    }
    object service = getService("warehouse");
    if (direction == "deposit")
    {
        result = service->transferPersonalInventoryToWarehouse(User,
            selectedItem, quantity, useLocation, useRequestId);
    }
    else if (direction == "withdraw")
    {
        result = service->transferWarehouseToPersonalInventory(User,
            selectedItem, quantity, useLocation, useRequestId);
    }

    if (result)
    {
        tell_object(User, configuration->decorate(
            sprintf("Transferred %d unit%s of %s %s the warehouse.",
                quantity, quantity == 1 ? "" : "s", selectedItem,
                direction == "deposit" ? "into" : "out of"),
            "success", "quests", User->colorConfiguration()));
    }
    else
    {
        if (function_exists("personalWarehouseTransferNeedsReconnect", User) &&
            User->personalWarehouseTransferNeedsReconnect())
        {
            tell_object(User, configuration->decorate(
                "The transfer save outcome is unknown. Reconnect before "
                "saving or retrying.",
                "failure", "selector", User->colorConfiguration()));
        }
        else
        {
            tell_object(User, configuration->decorate(
                "The transfer could not be completed; no stock was moved.",
                "failure", "selector", User->colorConfiguration()));
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Personal Warehouse Transfer";
    Type = "Personal Warehouse Transfer";
    Data = ([]);
    direction = "";
    selectedItem = "";
    lastTransferSignature = "";
    lastTransferRequestId = "";
    maximumQuantity = 0;
    awaitingCustomQuantity = 0;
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
            else if (type == "deposit" || type == "withdraw")
            {
                direction = type;
                selectedItem = "";
                setUpUserForSelection();
            }
            else if (type == "item")
            {
                selectedItem = Data[selection]["item"];
                maximumQuantity = Data[selection]["maxQuantity"];
                setUpUserForSelection();
            }
            else if (type == "quantity")
            {
                ret = completeTransfer(Data[selection]["quantity"]) ? 1 :
                    -1;
            }
            else if (type == "resume pending")
            {
                mapping pending = User->getPendingPersonalWarehouseTransfer();
                if (mappingp(pending) && sizeof(pending))
                {
                    ret = completeTransfer(pending["quantity"],
                        pending["request id"], pending["location"]) ? 1 : -1;
                }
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

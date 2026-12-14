//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string Location;
private string direction;
private string selectedBlueprint;
private string selectedOperationId;
private string selectedPortName;
private int maximumQuantity;
private int awaitingCustomQuantity;
private int mode;

/////////////////////////////////////////////////////////////////////////////
public nomask void setLocation(string location)
{
    Location = location;
}

/////////////////////////////////////////////////////////////////////////////
private mapping storehouse()
{
    return getService("domain")->getDomainStorehouse(User, Location);
}

/////////////////////////////////////////////////////////////////////////////
private int storehouseUsedSpace(mapping inventory)
{
    int ret = 0;
    if (mappingp(inventory))
    {
        foreach (string blueprint, mixed quantity in inventory)
        {
            if (intp(quantity) && quantity > 0)
            {
                ret += quantity;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int hasItems(mapping inventory)
{
    int ret = 0;
    if (mappingp(inventory))
    {
        foreach (string blueprint, mixed quantity in inventory)
        {
            if (intp(quantity) && quantity > 0)
            {
                ret = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void addCancelOption(int counter)
{
    Data[to_string(counter)] = ([
        "name": "Return to Task Management",
        "type": "cancel",
        "description": "Return to the holding task menu.",
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping availablePortNames()
{
    mapping ret = ([]);
    object tradingService = getService("trading");
    object warehouseService = getService("warehouse");

    if (User && objectp(tradingService) && objectp(warehouseService))
    {
        foreach (object port in tradingService->getAvailablePorts())
        {
            if (objectp(port) && port->isPort() &&
                stringp(port->getPortName()) &&
                stringp(port->getPortAnchor()) &&
                sizeof(port->getPortAnchor()) &&
                warehouseService->hasWarehouseAtLocation(User,
                    port->getPortName()) &&
                warehouseService->getWarehouseLeaseStatus(User,
                    port->getPortName())["active"])
            {
                ret[port->getPortName()] = 1;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int availablePortCapacity(string portName)
{
    int ret = 0;
    object warehouseService = getService("warehouse");

    if (member(availablePortNames(), portName) &&
        warehouseService->hasWarehouseAtLocation(User, portName))
    {
        mapping warehouse = User->getWarehouse(portName);
        mapping inventory = mappingp(warehouse["inventory"]) ?
            warehouse["inventory"] : ([]);
        int used = storehouseUsedSpace(inventory);
        if (intp(warehouse["capacity"]) &&
            warehouse["capacity"] > used)
        {
            ret = warehouse["capacity"] - used;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void setupPortChoices()
{
    Description = "Select an existing, leased, authored port warehouse.";
    int counter = 1;
    foreach (string portName in sort_array(
        m_indices(availablePortNames()), (: $1 > $2 :)))
    {
        Data[to_string(counter++)] = ([
            "name": portName,
            "type": "port",
            "port": portName,
            "description": sprintf("Link this storehouse to %s.",
                portName),
            "canShow": 1
        ]);
    }
    if (counter == 1)
    {
        Description = "No authorized port warehouses are available. "
            "Lease a warehouse at an authored port first.";
    }
    addCancelOption(counter);
}

/////////////////////////////////////////////////////////////////////////////
private void setupPortTransferItems()
{
    mapping inventory = storehouse()["inventory"];
    int free = availablePortCapacity(selectedPortName);
    int counter = 1;

    Description = sprintf("Select stored materials to transfer to %s. "
        "This moves ledger stock only; it does not dispatch cargo.",
        selectedPortName);
    foreach (string blueprint, mixed available in inventory)
    {
        int maxQuantity = intp(available) && available > 0 ?
            available : 0;
        if (maxQuantity > free)
        {
            maxQuantity = free;
        }
        if (maxQuantity > 0 &&
            getService("warehouse")->isRegisteredWarehouseCommodity(User,
                blueprint))
        {
            object item = load_object(blueprint);
            string itemName = objectp(item) ?
                item->query("name") : blueprint;
            Data[to_string(counter++)] = ([
                "name": itemName,
                "type": "item",
                "blueprint": blueprint,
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
private void setupDirectionChoices()
{
    mapping state = storehouse();
    mapping inventory = mappingp(state["inventory"]) ?
        state["inventory"] : ([]);
    mapping personalItems =
        getService("warehouse")->getPersonalWarehouseInventory(User);
    int space = state["capacity"] - storehouseUsedSpace(inventory);
    int uncertain = getService("domain")->
        domainStorehouseTransferNeedsReconnect(User);
    mapping pending = mappingp(state["pending selector action"]) ?
        state["pending selector action"] : ([]);

    if (mappingp(pending) && stringp(pending["operation id"]))
    {
        Description = sprintf("Recover the pending %s of %d unit%s of %s "
            "at %s.", pending["direction"], pending["quantity"],
            pending["quantity"] == 1 ? "" : "s", pending["item"],
            Location);
        Data["1"] = ([
            "name": "Recover Previous Transfer",
            "type": "recover",
            "action": pending,
            "description": "Replay the saved transfer safely.",
            "canShow": !uncertain
        ]);
        addCancelOption(2);
    }
    else
    {
        Description = state["active"] ?
            sprintf("Domain storehouse at %s: %d of %d units stored.",
                Location, storehouseUsedSpace(inventory), state["capacity"]) :
            sprintf("Storehouse at %s is inactive; %d retained unit%s may "
                "be withdrawn, but new deposits are unavailable.",
                Location, storehouseUsedSpace(inventory),
                storehouseUsedSpace(inventory) == 1 ? "" : "s");
        Description += sprintf(" Linked port warehouse: %s.",
            stringp(state["port link"]) ? state["port link"] : "none");
        if (uncertain)
        {
            Description += " Save outcome is uncertain; reconnect before "
                "retrying transfers.";
        }
        Data["1"] = ([
            "name": "Deposit Personal Materials",
            "type": "deposit",
            "description": "Store eligible registered material stacks.",
            "canShow": state["active"] && !uncertain && space > 0 &&
                hasItems(personalItems)
        ]);
        Data["2"] = ([
            "name": "Withdraw Materials",
            "type": "withdraw",
            "description": "Move stored materials into personal inventory.",
            "canShow": !uncertain && hasItems(inventory)
        ]);
        Data["3"] = ([
            "name": "Configure Port Warehouse Link",
            "type": "configure port",
            "description": "Link this storehouse to an existing, leased "
                "warehouse at an authored port.",
            "canShow": state["active"] && !uncertain
        ]);
        Data["4"] = ([
            "name": "Transfer Materials to Port Warehouse",
            "type": "port transfer",
            "description": "Transfer ledger stock to the linked port "
                "warehouse; no cargo is hauled.",
            "canShow": state["active"] && !uncertain &&
                stringp(state["port link"]) &&
                availablePortCapacity(state["port link"]) > 0 &&
                hasItems(inventory)
        ]);
        addCancelOption(5);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void setupItemChoices()
{
    mapping state = storehouse();
    mapping inventory = mappingp(state["inventory"]) ?
        state["inventory"] : ([]);
    mapping items = direction == "deposit" ?
        getService("warehouse")->getPersonalWarehouseInventory(User) :
        inventory;
    int space = state["capacity"] - storehouseUsedSpace(inventory);
    int counter = 1;

    Description = direction == "deposit" ?
        "Select a personal material blueprint to deposit." :
        "Select a stored material blueprint to withdraw.";
    foreach (string blueprint, mixed available in items)
    {
        int maxQuantity = intp(available) ? available : 0;
        if (direction == "deposit" && space < maxQuantity)
        {
            maxQuantity = space;
        }
        if (intp(available) && available > 0 && maxQuantity > 0 &&
            getService("warehouse")->isRegisteredWarehouseCommodity(User,
                blueprint))
        {
            object item = load_object(blueprint);
            string itemName = objectp(item) ?
                item->query("name") : blueprint;
            Data[to_string(counter++)] = ([
                "name": itemName,
                "type": "item",
                "blueprint": blueprint,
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
    Description = sprintf("Select a quantity of %s (1-%d).",
        selectedBlueprint, maximumQuantity);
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
    if (selectedBlueprint && sizeof(selectedBlueprint))
    {
        setupQuantityChoices();
    }
    else if (mode == 1)
    {
        setupPortChoices();
    }
    else if (mode == 2)
    {
        setupPortTransferItems();
    }
    else if (direction == "deposit" || direction == "withdraw")
    {
        setupItemChoices();
    }
    else
    {
        setupDirectionChoices();
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int completeTransfer(int quantity, string operationId)
{
    int ret = 0;
    int acknowledged = 0;
    object service = getService("domain");
    if (!stringp(operationId) || !sizeof(operationId))
    {
        operationId = sprintf("domain-storehouse-%d-%d", time(),
            random(1000000000));
    }
    selectedOperationId = operationId;
    if (direction == "deposit")
    {
        ret = service->transferPersonalInventoryToDomainStorehouse(User,
            selectedBlueprint, quantity, Location, operationId);
    }
    else if (direction == "withdraw")
    {
        ret = service->transferDomainStorehouseToPersonalInventory(User,
            selectedBlueprint, quantity, Location, operationId);
    }
    else if (direction == "port transfer")
    {
        ret = service->transferDomainStorehouseToPortForPlayer(User,
            selectedBlueprint, quantity, Location, operationId,
            selectedPortName);
    }

    if (ret)
    {
        acknowledged = service->acknowledgeDomainStorehouseTransfer(User,
            Location, operationId);
    }

    if (ret && !acknowledged)
    {
        tell_object(User, configuration->decorate(
            "The transfer completed, but its recovery marker could not be "
            "cleared. Reconnect before retrying transfers.",
            "failure", "selector", User->colorConfiguration()));
    }
    else if (ret)
    {
        tell_object(User, configuration->decorate(
            direction == "port transfer" ?
                sprintf("Transferred %d unit%s of %s from the domain "
                    "storehouse to %s. No cargo was hauled.",
                    quantity, quantity == 1 ? "" : "s", selectedBlueprint,
                    selectedPortName) :
                sprintf("Transferred %d unit%s of %s %s the domain "
                    "storehouse.", quantity, quantity == 1 ? "" : "s",
                    selectedBlueprint,
                    direction == "deposit" ? "into" : "out of"),
            "success", "quests", User->colorConfiguration()));
    }
    else if (service->domainStorehouseTransferNeedsReconnect(User))
    {
        tell_object(User, configuration->decorate(
            "The save outcome is unknown. Reconnect before saving or "
            "retrying this transfer.",
            "failure", "selector", User->colorConfiguration()));
    }
    else
    {
        tell_object(User, configuration->decorate(
            "The transfer could not be completed; no stock was moved.",
            "failure", "selector", User->colorConfiguration()));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recoverTransfer(mapping action)
{
    int ret = 0;
    if (mappingp(action) &&
        (action["direction"] == "deposit" ||
            action["direction"] == "withdraw" ||
            action["direction"] == "port transfer") &&
        stringp(action["item"]) && intp(action["quantity"]))
    {
        direction = action["direction"];
        selectedBlueprint = action["item"];
        selectedOperationId = action["operation id"];
        selectedPortName = action["port"];
        ret = completeTransfer(action["quantity"], selectedOperationId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Domain Storehouse";
    Type = "Domain Storehouse";
    Data = ([]);
    direction = "";
    selectedBlueprint = "";
    selectedOperationId = "";
    selectedPortName = "";
    maximumQuantity = 0;
    awaitingCustomQuantity = 0;
    mode = 0;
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
            int isInteger =
                sizeof(regexp(({ selection }), "^[0-9]+$"));
            if (isInteger && quantity > 0 && quantity <= maximumQuantity)
            {
                ret = completeTransfer(quantity, selectedOperationId) ?
                    1 : -1;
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
            else if (type == "recover")
            {
                ret = recoverTransfer(Data[selection]["action"]) ? 1 : -1;
            }
            else if (type == "deposit" || type == "withdraw")
            {
                direction = type;
                selectedBlueprint = "";
                selectedOperationId = "";
                setUpUserForSelection();
            }
            else if (type == "configure port")
            {
                mode = 1;
                setUpUserForSelection();
            }
            else if (type == "port transfer")
            {
                mode = 2;
                selectedPortName = storehouse()["port link"];
                setUpUserForSelection();
            }
            else if (type == "port")
            {
                if (member(availablePortNames(), Data[selection]["port"]) &&
                    getService("domain")->
                        configureDomainStorehousePortForPlayer(User,
                            Location, Data[selection]["port"]))
                {
                    tell_object(User, sprintf("Linked this storehouse to "
                        "the %s port warehouse.\n",
                        Data[selection]["port"]));
                }
                else
                {
                    tell_object(User, "That port warehouse is not "
                        "authorized or could not be saved.\n");
                }
                mode = 0;
                setUpUserForSelection();
            }
            else if (type == "item")
            {
                selectedBlueprint = Data[selection]["blueprint"];
                selectedOperationId = "";
                maximumQuantity = Data[selection]["maxQuantity"];
                if (mode == 2)
                {
                    direction = "port transfer";
                }
                setUpUserForSelection();
            }
            else if (type == "quantity")
            {
                ret = completeTransfer(Data[selection]["quantity"],
                    selectedOperationId) ? 1 : -1;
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

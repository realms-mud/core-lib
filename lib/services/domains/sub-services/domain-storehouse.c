//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask string storehouseItemBlueprint(object item)
{
    string ret = "";
    if (objectp(item))
    {
        ret = regreplace(object_name(item), "#.*$", "", 1) + ".c";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int storehouseOwner(object user, string location)
{
    int ret = objectp(user) &&
        function_exists("getPlayerHoldingLocations", user) &&
        function_exists("hasCompletedDomainStorehouseForService", user) &&
        function_exists("hasDomainStorehouseLedgerForService", user);

    if (ret)
    {
        ret = member(user->getPlayerHoldingLocations(), location) > -1 &&
            (user->hasCompletedDomainStorehouseForService(location) ||
                user->hasDomainStorehouseLedgerForService(location));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainStorehouseCapacity()
{
    return this_object()->getDomainStorageCapacity("warehouse");
}

/////////////////////////////////////////////////////////////////////////////
private nomask int domainStorehouseUsedSpace(mapping inventory)
{
    int ret = 0;
    if (mappingp(inventory))
    {
        foreach (string item, mixed quantity in inventory)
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
private nomask mapping storehouseState(object user, string location)
{
    mapping ret = ([]);
    if (storehouseOwner(user, location))
    {
        int active =
            user->hasCompletedDomainStorehouseForService(location);
        mapping stored = user->getDomainStorehouseForService(location);
        ret = mappingp(stored) ? stored + ([]) : ([]);
        ret["active"] = active;
        ret["capacity"] = active ? domainStorehouseCapacity() : 0;
        ret["inventory"] = mappingp(stored["inventory"]) ?
            stored["inventory"] : ([]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int setStorehouseInventory(object user, string location,
    mapping storehouse)
{
    int ret = 0;
    if (objectp(user) && mappingp(storehouse) &&
        function_exists("setDomainStorehouseInventoryForService", user))
    {
        ret = user->setDomainStorehouseInventoryForService(location,
            storehouse);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int canonicalStorehouseOperationId(string operationId)
{
    int ret = stringp(operationId) && sizeof(operationId) <= 64 &&
        sizeof(regexp(({ operationId }),
            "^domain-storehouse-[0-9]+-[0-9]+$"));
    int timestamp;
    int nonce;
    if (ret)
    {
        ret = sscanf(operationId, "domain-storehouse-%d-%d",
            timestamp, nonce) == 2 &&
            operationId == sprintf("domain-storehouse-%d-%d",
                timestamp, nonce);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping storehouseRecord(mapping state)
{
    mapping ret = mappingp(state) ? state + ([]) : ([]);
    m_delete(ret, "capacity");
    m_delete(ret, "active");
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping storehouseOperation(string operationId,
    string direction, string blueprint, int quantity, string location)
{
    return ([
        "operation id": operationId,
        "direction": direction,
        "item": blueprint,
        "quantity": quantity,
        "location": location
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int storehouseReceiptStatus(mapping state,
    string operationId, string direction, string blueprint, mixed quantity,
    string location)
{
    int ret = 0;
    mapping receipts = mappingp(state["transfer receipts"]) ?
        state["transfer receipts"] : ([]);
    mapping receipt = receipts[operationId];
    if (mappingp(receipt))
    {
        ret = intp(quantity) &&
            receipt["direction"] == direction &&
            receipt["item"] == blueprint &&
            receipt["quantity"] == quantity &&
            receipt["location"] == location ? 1 : -1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int playerStorehouseOperationStatus(object user,
    mapping state, string operationId, string direction, string blueprint,
    mixed quantity, string location)
{
    int ret;
    mapping otherStorehouse;
    int operationStatus;
    ret = storehouseReceiptStatus(state, operationId, direction, blueprint,
        quantity, location);
    if (!ret && objectp(user) &&
        function_exists("getPlayerHoldingLocations", user))
    {
        foreach (string holding in user->getPlayerHoldingLocations())
        {
            if (holding != location)
            {
                otherStorehouse =
                    user->getDomainStorehouseForService(holding);
                operationStatus = storehouseReceiptStatus(otherStorehouse,
                    operationId, direction, blueprint, quantity, location);
                if (operationStatus)
                {
                    ret = -1;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void recordStorehouseOperation(mapping state,
    string operationId, string direction, string blueprint, int quantity,
    string location)
{
    mapping receipts = mappingp(state["transfer receipts"]) ?
        state["transfer receipts"] + ([]) : ([]);
    string *order = pointerp(state["transfer receipt order"]) ?
        state["transfer receipt order"] + ({}) : ({});
    mapping operation = storehouseOperation(operationId, direction,
        blueprint, quantity, location);

    receipts[operationId] = operation + (["status": "committed"]);
    order += ({ operationId });
    while (sizeof(order) > 64)
    {
        m_delete(receipts, order[0]);
        order = order[1..];
    }
    state["transfer receipts"] = receipts;
    state["transfer receipt order"] = order;
    state["transfer intent"] = operation;
    state["pending selector action"] = operation;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping selectPersonalStorehouseItems(object user,
    string blueprint, int quantity)
{
    mapping ret = ([
        "items": ({}),
        "consumed": ([]),
        "original": ([]),
        "remaining": quantity
    ]);

    object warehouseService = getService("warehouse");
    foreach (object item in all_inventory(user))
    {
        if (ret["remaining"] > 0 &&
            warehouseService->isEligiblePersonalWarehouseItem(user, item) &&
            storehouseItemBlueprint(item) == blueprint)
        {
            int stack = item->query("quantity");
            if (intp(stack) && stack > 0)
            {
                int used = stack < ret["remaining"] ?
                    stack : ret["remaining"];
                ret["items"] += ({ item });
                ret["consumed"][item] = used;
                ret["original"][item] = stack;
                ret["remaining"] -= used;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int updateStorehouseDepositStacks(mapping transfer)
{
    int ret = 1;
    foreach (object item in transfer["items"])
    {
        if (transfer["consumed"][item] < transfer["original"][item])
        {
            int remaining = transfer["original"][item] -
                transfer["consumed"][item];
            ret &&= item->set("quantity", remaining) &&
                item->query("quantity") == remaining;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restoreStorehouseDepositStacks(mapping transfer)
{
    foreach (object item in transfer["items"])
    {
        if (objectp(item) &&
            transfer["consumed"][item] < transfer["original"][item])
        {
            item->set("quantity", transfer["original"][item]);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask object *removedStorehouseDepositStacks(mapping transfer)
{
    object *ret = ({});
    foreach (object item in transfer["items"])
    {
        if (transfer["consumed"][item] == transfer["original"][item])
        {
            ret += ({ item });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void destroyStorehouseDepositStacks(mapping transfer)
{
    foreach (object item in transfer["items"])
    {
        if (transfer["consumed"][item] == transfer["original"][item])
        {
            destruct(item);
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int persistStorehouseTransfer(object user,
    object *removedItems)
{
    int ret = 0;
    if (objectp(user) && function_exists("persistPlayerState", user))
    {
        mixed failure = catch(ret = user->persistPlayerState(removedItems);
            nolog);
        if (failure)
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int rollbackStorehouseTransfer(object user, string location,
    mapping storehouse, mapping transfer)
{
    int ret = setStorehouseInventory(user, location, storehouse);
    if (ret && mappingp(transfer))
    {
        restoreStorehouseDepositStacks(transfer);
    }
    if (!ret)
    {
        raise_error("Could not roll back an unsaved domain storehouse "
            "transfer.\n");
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasDomainStorehouse(object user, string location)
{
    return objectp(user) &&
        function_exists("getPlayerHoldingLocations", user) &&
        function_exists("hasCompletedDomainStorehouseForService", user) &&
        member(user->getPlayerHoldingLocations(), location) > -1 &&
        user->hasCompletedDomainStorehouseForService(location);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasRetainedDomainStorehouse(object user, string location)
{
    mapping state = storehouseState(user, location);
    return mappingp(state) && !state["active"] &&
        (domainStorehouseUsedSpace(state["inventory"]) > 0 ||
            (mappingp(state["pending selector action"]) &&
                sizeof(state["pending selector action"])));
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getDomainStorehouse(object user, string location)
{
    return storehouseState(user, location);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int domainStorehouseTransferNeedsReconnect(object user)
{
    int ret = 0;
    if (objectp(user) &&
        function_exists("domainStorehouseTransferNeedsReconnect", user))
    {
        ret = user->domainStorehouseTransferNeedsReconnect();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int transferPersonalInventoryToDomainStorehouse(object user,
    string blueprint, mixed quantity, string location, string operationId)
{
    int ret = 0;
    mapping state = storehouseState(user, location);
    mapping personalItems = getService("warehouse")->
        getPersonalWarehouseInventory(user);

    if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        playerStorehouseOperationStatus(user, state, operationId, "deposit",
            blueprint, quantity, location) == 1)
    {
        ret = 1;
    }
    else if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        state["active"] &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        !playerStorehouseOperationStatus(user, state, operationId,
            "deposit", blueprint, quantity, location) &&
        intp(quantity) && quantity > 0 &&
        getService("warehouse")->isRegisteredWarehouseCommodity(user,
            blueprint) &&
        member(personalItems, blueprint) &&
        personalItems[blueprint] >= quantity)
    {
        mapping originalStorehouse = storehouseRecord(state);
        mapping inventory = state["inventory"] + ([]);
        int used = domainStorehouseUsedSpace(inventory);
        mapping transfer = selectPersonalStorehouseItems(user, blueprint,
            quantity);
        if (used + quantity <= state["capacity"] &&
            transfer["remaining"] == 0 &&
            updateStorehouseDepositStacks(transfer))
        {
            object *removedItems = removedStorehouseDepositStacks(transfer);
            inventory[blueprint] = member(inventory, blueprint) ?
                inventory[blueprint] + quantity : quantity;
            state["inventory"] = inventory;
            recordStorehouseOperation(state, operationId, "deposit",
                blueprint, quantity, location);
            if (setStorehouseInventory(user, location,
                storehouseRecord(state)))
            {
                ret = persistStorehouseTransfer(user, removedItems);
                if (ret)
                {
                    destroyStorehouseDepositStacks(transfer);
                }
                else
                {
                    rollbackStorehouseTransfer(user, location,
                        originalStorehouse, transfer);
                }
            }
            else
            {
                restoreStorehouseDepositStacks(transfer);
            }
        }
        else
        {
            restoreStorehouseDepositStacks(transfer);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int transferDomainStorehouseToPersonalInventory(object user,
    string blueprint, mixed quantity, string location, string operationId)
{
    int ret = 0;
    mapping state = storehouseState(user, location);
    if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        playerStorehouseOperationStatus(user, state, operationId, "withdraw",
            blueprint, quantity, location) == 1)
    {
        ret = 1;
    }
    else if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user) &&
        !playerStorehouseOperationStatus(user, state, operationId,
            "withdraw", blueprint, quantity, location) &&
        intp(quantity) && quantity > 0 &&
        getService("warehouse")->isRegisteredWarehouseCommodity(user,
            blueprint) &&
        mappingp(state["inventory"]) &&
        member(state["inventory"], blueprint) &&
        intp(state["inventory"][blueprint]) &&
        state["inventory"][blueprint] >= quantity)
    {
        object item = clone_object(blueprint);
        object *noRemovedItems = ({});
        mapping originalStorehouse = storehouseRecord(state);
        mapping inventory = state["inventory"] + ([]);
        if (objectp(item) && item->set("quantity", quantity) &&
            item->query("quantity") == quantity &&
            getService("warehouse")->isEligiblePersonalWarehouseItem(user,
                item) &&
            user->canCarry(item))
        {
            move_object(item, user);
            if (environment(item) == user)
            {
                inventory[blueprint] -= quantity;
                if (inventory[blueprint] <= 0)
                {
                    m_delete(inventory, blueprint);
                }
                state["inventory"] = inventory;
                recordStorehouseOperation(state, operationId, "withdraw",
                    blueprint, quantity, location);
                if (setStorehouseInventory(user, location,
                    storehouseRecord(state)))
                {
                    ret = persistStorehouseTransfer(user, noRemovedItems);
                    if (!ret)
                    {
                        rollbackStorehouseTransfer(user, location,
                            originalStorehouse, 0);
                        destruct(item);
                    }
                }
                else
                {
                    destruct(item);
                }
            }
            else
            {
                destruct(item);
            }
        }
        else if (objectp(item))
        {
            destruct(item);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int acknowledgeDomainStorehouseTransfer(object user,
    string location, string operationId)
{
    int ret = 0;
    mapping state = storehouseState(user, location);
    mapping pending = mappingp(state["pending selector action"]) ?
        state["pending selector action"] : ([]);

    if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        pending["operation id"] == operationId &&
        !domainStorehouseTransferNeedsReconnect(user))
    {
        mapping originalStorehouse = storehouseRecord(state);
        m_delete(state, "pending selector action");
        if (setStorehouseInventory(user, location, storehouseRecord(state)))
        {
            ret = persistStorehouseTransfer(user, ({}));
            if (!ret)
            {
                setStorehouseInventory(user, location, originalStorehouse);
            }
        }
    }
    else if (objectp(user) && canonicalStorehouseOperationId(operationId) &&
        mappingp(state) && sizeof(state) &&
        !domainStorehouseTransferNeedsReconnect(user))
    {
        mapping receipts = mappingp(state["transfer receipts"]) ?
            state["transfer receipts"] : ([]);
        mapping receipt = receipts[operationId];
        ret = mappingp(receipt) && receipt["status"] == "committed" &&
            receipt["location"] == location;
    }
    return ret;
}

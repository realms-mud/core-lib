//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/warehouse-sub-services/core.c";

/////////////////////////////////////////////////////////////////////////////
public nomask int warehouseLeaseFee()
{
    return 100;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int warehouseLeaseDuration()
{
    return 2592000;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getWarehouseLeaseStatus(object user, string location)
{
    mapping warehouse = objectp(user) &&
        function_exists("getWarehouseState", user) ?
        user->getWarehouseState(location) : ([]);
    int exists = mappingp(warehouse) &&
        intp(warehouse["capacity"]) &&
        mappingp(warehouse["inventory"]);
    int expiry = exists && intp(warehouse["rent paid"]) ?
        warehouse["rent paid"] : 0;
    int active = exists && expiry > time();
    string leaseStatusText = exists ?
        (active ? "active" : "expired") : "not leased";

    return ([
        "exists": exists,
        "active": active,
        "expiry": expiry,
        "status": leaseStatusText,
        "fee": warehouseLeaseFee(),
        "duration": warehouseLeaseDuration()
    ]);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int leaseWarehouse(object user, string location)
{
    int ret = 0;
    object tradingService = getService("trading");

    if (objectp(user) && stringp(location) && sizeof(location) &&
        function_exists("getWarehouseState", user) &&
        function_exists("setWarehouseState", user) &&
        function_exists("removeWarehouseState", user) &&
        objectp(tradingService))
    {
        mapping originalWarehouse = user->getWarehouseState(location);
        mapping originalFinancial = tradingService->getFinancialState(user);
        int hadWarehouse = mappingp(originalWarehouse) &&
            intp(originalWarehouse["capacity"]) &&
            mappingp(originalWarehouse["inventory"]);

        if (mappingp(originalFinancial) &&
            intp(originalFinancial["cash"]) &&
            originalFinancial["cash"] >= warehouseLeaseFee())
        {
            mapping warehouse = hadWarehouse ?
                user->getWarehouseState(location) : ([
                    "capacity": 10000,
                    "inventory": ([]),
                    "rent paid": 0
                ]);
            int leaseBase = hadWarehouse &&
                intp(warehouse["rent paid"]) &&
                warehouse["rent paid"] > time() ?
                warehouse["rent paid"] : time();
            warehouse["rent paid"] =
                leaseBase + warehouseLeaseDuration();

            mapping financial = originalFinancial + ([]);
            financial["cash"] -= warehouseLeaseFee();
            int warehouseUpdated =
                user->setWarehouseState(location, warehouse);
            int financialUpdated = warehouseUpdated &&
                tradingService->setFinancialState(user, financial);

            if (financialUpdated && function_exists(
                "persistTraderStateForService", user))
            {
                ret = user->persistTraderStateForService();
            }

            if (!ret)
            {
                if (hadWarehouse)
                {
                    user->setWarehouseState(location, originalWarehouse);
                }
                else
                {
                    user->removeWarehouseState(location);
                }
                tradingService->setFinancialState(user,
                    originalFinancial);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getPersonalWarehouseInventory(object user)
{
    mapping ret = ([]);
    if (objectp(user))
    {
        object *items = all_inventory(user);
        foreach (object item in items)
        {
            if (isPersonalWarehouseCommodity(user, item) &&
                (!function_exists("isEquipped", user) ||
                    !user->isEquipped(item)))
            {
                string blueprint = personalItemBlueprintPath(item);
                int quantity = item->query("quantity");
                if (intp(quantity) && quantity > 0)
                {
                    ret[blueprint] = member(ret, blueprint) ?
                        ret[blueprint] + quantity : quantity;
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isEligiblePersonalWarehouseItem(object user, object item)
{
    return isPersonalWarehouseCommodity(user, item);
}

/////////////////////////////////////////////////////////////////////////////
public nomask int hasWarehouseAtLocation(object user, string location)
{
    int ret = 0;
    mapping warehouse = ([]);

    if (stringp(location) && sizeof(location) && objectp(user) &&
        function_exists("getWarehouseState", user))
    {
        warehouse = user->getWarehouseState(location);
        ret = mappingp(warehouse) &&
            intp(warehouse["capacity"]) &&
            mappingp(warehouse["inventory"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int addDomainFacilityStockToWarehouse(object user,
    string item, int quantity, string location)
{
    int ret = 0;
    if (objectp(user) && validWarehouseTransfer(item, quantity) &&
        stringp(location) && sizeof(location) &&
        isRegisteredWarehouseCommodity(user, item) &&
        hasWarehouseAtLocation(user, location) &&
        getWarehouseLeaseStatus(user, location)["active"])
    {
        mapping warehouse = user->getWarehouse(location);
        if (warehouseHasCapacity(warehouse, quantity))
        {
            if (!member(warehouse["inventory"], item))
            {
                warehouse["inventory"][item] = 0;
            }
            warehouse["inventory"][item] += quantity;
            ret = user->setWarehouseState(location, warehouse);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int removeFromWarehouse(object user, string item,
    int quantity, string location)
{
    int ret = 0;
    string useLocation = warehouseLocation(user, location);
    if (objectp(user) && validWarehouseTransfer(item, quantity) &&
        stringp(useLocation) && sizeof(useLocation) &&
        getWarehouseLeaseStatus(user, useLocation)["active"])
    {
        mapping warehouse = user->getWarehouse(useLocation);
        if (mappingp(warehouse["inventory"]) &&
            member(warehouse["inventory"], item) &&
            intp(warehouse["inventory"][item]) &&
            warehouse["inventory"][item] >= quantity)
        {
            warehouse["inventory"][item] -= quantity;
            if (warehouse["inventory"][item] <= 0)
            {
                m_delete(warehouse["inventory"], item);
            }
            ret = user->setWarehouseState(useLocation, warehouse);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping selectPersonalTransferItems(object user,
    string itemBlueprint, int quantity)
{
    mapping ret = ([
        "items": ({ }),
        "consumed": ([]),
        "original": ([]),
        "remaining": quantity
    ]);
    object *items = all_inventory(user);

    foreach (object item in items)
    {
        int remaining = ret["remaining"];
        if (remaining > 0 && isPersonalWarehouseCommodity(user, item) &&
            personalItemBlueprintPath(item) == itemBlueprint &&
            (!function_exists("isEquipped", user) ||
                !user->isEquipped(item)))
        {
            int stack = item->query("quantity");
            if (intp(stack) && stack > 0)
            {
                int used = (stack < remaining) ? stack : remaining;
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
private nomask object findPersonalWarehouseStack(object user,
    string itemBlueprint)
{
    object ret = 0;
    object *items = all_inventory(user);

    foreach (object item in items)
    {
        if (!objectp(ret) && isPersonalWarehouseCommodity(user, item) &&
            personalItemBlueprintPath(item) == itemBlueprint &&
            (!function_exists("isEquipped", user) ||
                !user->isEquipped(item)))
        {
            int stack = item->query("quantity");
            if (intp(stack) && stack > 0)
            {
                ret = item;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int updatePersonalTransferStacks(mapping transfer)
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
private nomask void restorePersonalTransferStacks(mapping transfer)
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
private nomask void destroyTransferredPersonalStacks(mapping transfer)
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
private nomask int persistPersonalTransferState(object user,
    object *removedItems)
{
    int ret = 0;
    if (objectp(user) &&
        function_exists("persistPlayerState", user))
    {
        mixed failure = catch(ret =
            user->persistPlayerState(removedItems); nolog);
        if (failure)
        {
            ret = 0;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int personalTransferNeedsReconnect(object user)
{
    return objectp(user) &&
        function_exists("personalWarehouseTransferNeedsReconnect", user) &&
        user->personalWarehouseTransferNeedsReconnect();
}

/////////////////////////////////////////////////////////////////////////////
private nomask string personalTransferRequestId(string requestId)
{
    string ret = requestId;
    if (!stringp(ret) || !sizeof(ret))
    {
        ret = sprintf("warehouse-%d-%d", time(), random(1000000000));
    }
    if (sizeof(ret) > 128)
    {
        ret = "";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int personalTransferReceiptStatus(object user,
    string requestId, string direction, string itemBlueprint, mixed quantity,
    string location)
{
    int ret = 0;
    if (objectp(user) && function_exists(
        "getPersonalWarehouseTransferReceipt", user))
    {
        mapping receipt =
            user->getPersonalWarehouseTransferReceipt(requestId);
        if (mappingp(receipt) && sizeof(receipt))
        {
            ret = intp(quantity) &&
                receipt["direction"] == direction &&
                receipt["item"] == itemBlueprint &&
                receipt["quantity"] == quantity &&
                receipt["location"] == location ? 1 : -1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recordPersonalTransferReceipt(object user,
    string requestId, string direction, string itemBlueprint, int quantity,
    string location)
{
    int ret = 0;
    if (objectp(user) && function_exists(
        "recordPersonalWarehouseTransferReceipt", user))
    {
        ret = user->recordPersonalWarehouseTransferReceipt(requestId, ([
            "direction": direction,
            "item": itemBlueprint,
            "quantity": quantity,
            "location": location
        ]));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping personalTransferIntent(string requestId,
    string direction, string itemBlueprint, int quantity, string location)
{
    return ([
        "request id": requestId,
        "direction": direction,
        "item": itemBlueprint,
        "quantity": quantity,
        "location": location
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask int ensurePersonalTransferIntent(object user,
    string requestId, string direction, string itemBlueprint, int quantity,
    string location)
{
    int ret = 0;
    if (objectp(user) && function_exists(
        "setPendingPersonalWarehouseTransfer", user))
    {
        ret = user->setPendingPersonalWarehouseTransfer(
            personalTransferIntent(requestId, direction, itemBlueprint,
                quantity, location));
        if (ret)
        {
            ret = persistPersonalTransferState(user, ({}));
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void restorePersonalTransferIntent(object user,
    string requestId, string direction, string itemBlueprint, int quantity,
    string location)
{
    if (objectp(user) && function_exists(
        "setPendingPersonalWarehouseTransfer", user))
    {
        user->setPendingPersonalWarehouseTransfer(
            personalTransferIntent(requestId, direction, itemBlueprint,
                quantity, location));
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int clearPersonalTransferIntent(object user,
    string requestId)
{
    int ret = 0;
    if (objectp(user) && function_exists(
        "clearPendingPersonalWarehouseTransfer", user))
    {
        ret = user->clearPendingPersonalWarehouseTransfer(requestId);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void removePersonalTransferReceipt(object user,
    string requestId)
{
    if (objectp(user) && function_exists(
        "removePersonalWarehouseTransferReceipt", user))
    {
        user->removePersonalWarehouseTransferReceipt(requestId);
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask int commitPersonalWarehouseDeposit(object user,
    string itemBlueprint, int quantity, string location, mapping warehouse,
    mapping transfer, string requestId)
{
    int ret = 0;
    int updated = updatePersonalTransferStacks(transfer);
    mapping originalWarehouse = user->getWarehouse(location);
    object *removedItems = ({});

    if (updated)
    {
        foreach (object item in transfer["items"])
        {
            if (transfer["consumed"][item] ==
                transfer["original"][item])
            {
                removedItems += ({ item });
            }
        }
        if (member(warehouse["inventory"], itemBlueprint))
        {
            warehouse["inventory"][itemBlueprint] += quantity;
        }
        else
        {
            warehouse["inventory"][itemBlueprint] = quantity;
        }
        ret = user->setWarehouseState(location, warehouse);
        if (ret)
        {
            ret = recordPersonalTransferReceipt(user, requestId, "deposit",
                itemBlueprint, quantity, location);
            if (ret)
            {
                ret = clearPersonalTransferIntent(user, requestId);
                if (ret)
                {
                    ret = persistPersonalTransferState(user, removedItems);
                }
                if (ret)
                {
                    destroyTransferredPersonalStacks(transfer);
                }
                else
                {
                    user->setWarehouseState(location, originalWarehouse);
                    restorePersonalTransferStacks(transfer);
                    removePersonalTransferReceipt(user, requestId);
                    restorePersonalTransferIntent(user, requestId, "deposit",
                        itemBlueprint, quantity, location);
                }
            }
            else
            {
                user->setWarehouseState(location, originalWarehouse);
                restorePersonalTransferStacks(transfer);
            }
        }
        else
        {
            restorePersonalTransferStacks(transfer);
        }
    }
    else
    {
        restorePersonalTransferStacks(transfer);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int transferPersonalInventoryToWarehouse(object user,
    string itemBlueprint, mixed quantity, string location, string requestId)
{
    int ret = 0;
    string useLocation = warehouseLocation(user, location);
    string useRequestId = personalTransferRequestId(requestId);
    mapping personalInventory = getPersonalWarehouseInventory(user);

    if (objectp(user) && sizeof(useRequestId) &&
        !personalTransferNeedsReconnect(user) &&
        getWarehouseLeaseStatus(user, useLocation)["active"])
    {
        int receiptStatus = personalTransferReceiptStatus(user,
            useRequestId, "deposit", itemBlueprint, quantity, useLocation);
        if (receiptStatus == 1)
        {
            ret = 1;
        }
        else if (!receiptStatus &&
            isRegisteredWarehouseCommodity(user, itemBlueprint) &&
        validWarehouseTransfer(itemBlueprint, quantity) &&
        stringp(useLocation) && sizeof(useLocation) &&
        member(personalInventory, itemBlueprint) &&
        personalInventory[itemBlueprint] >= quantity)
        {
            mapping warehouse = user->getWarehouse(useLocation);
            if (warehouseHasCapacity(warehouse, quantity))
            {
                mapping transfer = selectPersonalTransferItems(user,
                    itemBlueprint, quantity);
                if (transfer["remaining"] == 0 &&
                    ensurePersonalTransferIntent(user, useRequestId,
                        "deposit", itemBlueprint, quantity, useLocation))
                {
                    ret = commitPersonalWarehouseDeposit(user, itemBlueprint,
                        quantity, useLocation, warehouse, transfer,
                        useRequestId);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask varargs int transferWarehouseToPersonalInventory(object user,
    string itemBlueprint, mixed quantity, string location, string requestId)
{
    int ret = 0;
    string useLocation = warehouseLocation(user, location);
    string useRequestId = personalTransferRequestId(requestId);
    if (objectp(user) && sizeof(useRequestId) &&
        !personalTransferNeedsReconnect(user) &&
        getWarehouseLeaseStatus(user, useLocation)["active"])
    {
        int receiptStatus = personalTransferReceiptStatus(user,
            useRequestId, "withdraw", itemBlueprint, quantity, useLocation);
        if (receiptStatus == 1)
        {
            ret = 1;
        }
        else if (!receiptStatus &&
            isRegisteredWarehouseCommodity(user, itemBlueprint) &&
            validWarehouseTransfer(itemBlueprint, quantity) &&
            stringp(useLocation) && sizeof(useLocation))
        {
            mapping warehouse = user->getWarehouse(useLocation);
            if (mappingp(warehouse["inventory"]) &&
                member(warehouse["inventory"], itemBlueprint) &&
                intp(warehouse["inventory"][itemBlueprint]) &&
                warehouse["inventory"][itemBlueprint] >= quantity)
            {
                mapping originalWarehouse = user->getWarehouse(useLocation);
                object existingStack = findPersonalWarehouseStack(user,
                    itemBlueprint);
                int originalStackQuantity = objectp(existingStack) ?
                    existingStack->query("quantity") : 0;
                int merge = objectp(existingStack);
                object item = clone_object(itemBlueprint);
                if (objectp(item) && item->set("quantity", quantity) &&
                    item->query("quantity") == quantity &&
                    user->canCarry(item))
                {
                    if (merge)
                    {
                        destruct(item);
                        item = existingStack;
                    }
                    if (ensurePersonalTransferIntent(user, useRequestId,
                        "withdraw", itemBlueprint, quantity, useLocation))
                    {
                        int itemReady = 0;
                        if (merge)
                        {
                            itemReady = item->set("quantity",
                                originalStackQuantity + quantity) &&
                                item->query("quantity") ==
                                    originalStackQuantity + quantity;
                        }
                        else
                        {
                            move_object(item, user);
                            itemReady = environment(item) == user;
                        }
                        if (itemReady)
                        {
                            if (removeFromWarehouse(user, itemBlueprint,
                                quantity, useLocation))
                            {
                                ret = recordPersonalTransferReceipt(user,
                                    useRequestId, "withdraw", itemBlueprint,
                                    quantity, useLocation);
                                if (ret)
                                {
                                    ret = clearPersonalTransferIntent(user,
                                        useRequestId);
                                    if (ret)
                                    {
                                        ret = persistPersonalTransferState(
                                            user, ({}));
                                    }
                                }
                                if (!ret)
                                {
                                    user->setWarehouseState(useLocation,
                                        originalWarehouse);
                                    if (merge)
                                    {
                                        item->set("quantity",
                                            originalStackQuantity);
                                    }
                                    removePersonalTransferReceipt(user,
                                        useRequestId);
                                    restorePersonalTransferIntent(user,
                                        useRequestId, "withdraw",
                                        itemBlueprint, quantity, useLocation);
                                    if (!merge)
                                    {
                                        destruct(item);
                                    }
                                }
                            }
                            else
                            {
                                user->setWarehouseState(useLocation,
                                    originalWarehouse);
                                if (merge)
                                {
                                    item->set("quantity",
                                        originalStackQuantity);
                                }
                                else
                                {
                                    destruct(item);
                                }
                            }
                        }
                        else
                        {
                            if (merge)
                            {
                                item->set("quantity",
                                    originalStackQuantity);
                            }
                            else
                            {
                                destruct(item);
                            }
                        }
                    }
                    else
                    {
                        if (merge)
                        {
                            item->set("quantity", originalStackQuantity);
                        }
                        else
                        {
                            destruct(item);
                        }
                    }
                }
                else if (objectp(item))
                {
                    destruct(item);
                }
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int storeInWarehouse(object user, string item, int quantity,
    string location)
{
    int ret = 0;
    string useLocation = warehouseLocation(user, location);
    if (objectp(user) && validWarehouseTransfer(item, quantity) &&
        stringp(useLocation) && sizeof(useLocation) &&
        getWarehouseLeaseStatus(user, useLocation)["active"])
    {
        mapping warehouse = user->getWarehouse(useLocation);
        if (mappingp(warehouse["inventory"]) &&
            warehouseHasCapacity(warehouse, quantity))
        {
            if (member(warehouse["inventory"], item))
            {
                warehouse["inventory"][item] += quantity;
            }
            else
            {
                warehouse["inventory"][item] = quantity;
            }
            ret = user->setWarehouseState(useLocation, warehouse);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int insertWarehouseCargo(object user, object vehicle,
    string item, int quantity)
{
    int ret = 0;
    if (function_exists("insertCargoForWarehouseTransfer", user))
    {
        ret = user->insertCargoForWarehouseTransfer(vehicle, item, quantity);
    }
    else if (objectp(vehicle))
    {
        ret = vehicle->addCargo(item, quantity);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int transferWarehouseToVehicle(object user, string item,
    mixed quantity, string location, object vehicle)
{
    int ret = 0;
    if (objectp(user) && validWarehouseTransfer(item, quantity) &&
        stringp(location) && sizeof(location) &&
        getWarehouseLeaseStatus(user, location)["active"] &&
        ownsVehicleAtLocation(user, vehicle, location) &&
        !getService("travel")->isVehicleOnPendingJourney(user, vehicle) &&
        !getService("holdingFleetDispatch")->
            isVehicleLockedForDispatch(user, vehicle))
    {
        mapping warehouse = user->getWarehouse(location);
        if (mappingp(warehouse["inventory"]) &&
            member(warehouse["inventory"], item) &&
            intp(warehouse["inventory"][item]) &&
            warehouse["inventory"][item] >= quantity &&
            vehicle->getFreeSpace() >= quantity)
        {
            int originalCargo = vehicle->getCargoQuantity(item);
            int inserted = insertWarehouseCargo(user, vehicle, item,
                quantity);
            if (inserted &&
                vehicle->getCargoQuantity(item) == originalCargo + quantity)
            {
                warehouse["inventory"][item] -= quantity;
                if (warehouse["inventory"][item] <= 0)
                {
                    m_delete(warehouse["inventory"], item);
                }
                ret = user->setWarehouseState(location, warehouse);
                if (!ret)
                {
                    restoreVehicleCargo(vehicle, item, originalCargo);
                }
            }
            else
            {
                restoreVehicleCargo(vehicle, item, originalCargo);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int transferVehicleToWarehouse(object user, string item,
    mixed quantity, string location, object vehicle)
{
    int ret = 0;
    if (objectp(user) && validWarehouseTransfer(item, quantity) &&
        stringp(location) && sizeof(location) &&
        getWarehouseLeaseStatus(user, location)["active"] &&
        ownsVehicleAtLocation(user, vehicle, location) &&
        !getService("travel")->isVehicleOnPendingJourney(user, vehicle) &&
        !getService("holdingFleetDispatch")->
            isVehicleLockedForDispatch(user, vehicle) &&
        vehicle->getCargoQuantity(item) >= quantity)
    {
        mapping warehouse = user->getWarehouse(location);
        if (mappingp(warehouse["inventory"]) &&
            warehouseHasCapacity(warehouse, quantity))
        {
            int originalCargo = vehicle->getCargoQuantity(item);
            int removed = vehicle->removeCargo(item, quantity);
            if (removed &&
                vehicle->getCargoQuantity(item) == originalCargo - quantity)
            {
                if (member(warehouse["inventory"], item))
                {
                    warehouse["inventory"][item] += quantity;
                }
                else
                {
                    warehouse["inventory"][item] = quantity;
                }
                ret = user->setWarehouseState(location, warehouse);
                if (!ret)
                {
                    restoreVehicleCargo(vehicle, item, originalCargo);
                }
            }
            else
            {
                restoreVehicleCargo(vehicle, item, originalCargo);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int loadFromWarehouseToVehicleForTradeRun(object user,
    string tradeRunId, string item, int quantity, string location)
{
    object vehicle = objectp(user) ?
        user->getVehicleForTradeRun(tradeRunId) : 0;
    string useLocation = warehouseLocation(user, location);
    int ret = objectp(vehicle) ? transferWarehouseToVehicle(user, item,
        quantity, useLocation, vehicle) : 0;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int unloadFromVehicleToWarehouseForTradeRun(object user,
    string tradeRunId, string item, int quantity, string location)
{
    object vehicle = objectp(user) ?
        user->getVehicleForTradeRun(tradeRunId) : 0;
    string useLocation = warehouseLocation(user, location);
    int ret = objectp(vehicle) ? transferVehicleToWarehouse(user, item,
        quantity, useLocation, vehicle) : 0;
    return ret;
}

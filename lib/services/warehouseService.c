//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/services/warehouse-sub-services/core.c";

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
        hasWarehouseAtLocation(user, location))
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
        stringp(useLocation) && sizeof(useLocation))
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
private nomask int commitPersonalWarehouseDeposit(object user,
    string itemBlueprint, int quantity, string location, mapping warehouse,
    mapping transfer)
{
    int ret = 0;
    int updated = updatePersonalTransferStacks(transfer);

    if (updated)
    {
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
            destroyTransferredPersonalStacks(transfer);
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
public nomask int transferPersonalInventoryToWarehouse(object user,
    string itemBlueprint, mixed quantity, string location)
{
    int ret = 0;
    string useLocation = warehouseLocation(user, location);
    mapping personalInventory = getPersonalWarehouseInventory(user);

    if (objectp(user) &&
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
            if (transfer["remaining"] == 0)
            {
                ret = commitPersonalWarehouseDeposit(user, itemBlueprint,
                    quantity, useLocation, warehouse, transfer);
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int transferWarehouseToPersonalInventory(object user,
    string itemBlueprint, mixed quantity, string location)
{
    int ret = 0;
    string useLocation = warehouseLocation(user, location);
    if (objectp(user) &&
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
            object item = clone_object(itemBlueprint);
            if (objectp(item) && item->set("quantity", quantity) &&
                item->query("quantity") == quantity &&
                user->canCarry(item))
            {
                move_object(item, user);
                if (environment(item) == user)
                {
                    if (removeFromWarehouse(user, itemBlueprint, quantity,
                        useLocation))
                    {
                        ret = 1;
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
        stringp(useLocation))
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
        ownsVehicleAtLocation(user, vehicle, location) &&
        !getService("travel")->isVehicleOnPendingJourney(user, vehicle))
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
        ownsVehicleAtLocation(user, vehicle, location) &&
        !getService("travel")->isVehicleOnPendingJourney(user, vehicle) &&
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

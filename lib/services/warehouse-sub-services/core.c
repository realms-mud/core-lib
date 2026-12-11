//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
protected nomask int validWarehouseTransfer(string item, mixed quantity)
{
    return stringp(item) && sizeof(item) && intp(quantity) &&
        quantity > 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int warehouseUsedSpace(mapping warehouse)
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
protected nomask int warehouseHasCapacity(mapping warehouse, int quantity)
{
    return mappingp(warehouse) &&
        intp(warehouse["capacity"]) &&
        warehouseUsedSpace(warehouse) + quantity <= warehouse["capacity"];
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string personalItemBlueprintPath(object item)
{
    string ret = "";
    if (objectp(item))
    {
        ret = regreplace(object_name(item), "#.*$", "", 1) + ".c";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask string warehouseLocation(object user, string location)
{
    string ret = location;
    if ((!stringp(ret) || !sizeof(ret)) &&
        objectp(user) && function_exists("getCurrentLocation", user))
    {
        ret = user->getCurrentLocation();
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int ownsVehicleAtLocation(object user, object vehicle,
    string location)
{
    object *fleet = objectp(user) &&
        function_exists("getVehicles", user) ? user->getVehicles() : ({});

    return objectp(vehicle) && stringp(location) && sizeof(location) &&
        member(fleet, vehicle) > -1 && vehicle->getLocation() == location;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int restoreVehicleCargo(object vehicle, string item,
    int originalQuantity)
{
    int ret = 0;
    if (objectp(vehicle))
    {
        int currentQuantity = vehicle->getCargoQuantity(item);
        if (currentQuantity > originalQuantity)
        {
            vehicle->removeCargo(item, currentQuantity - originalQuantity);
        }
        else if (currentQuantity < originalQuantity)
        {
            vehicle->addCargo(item, originalQuantity - currentQuantity);
        }
        ret = vehicle->getCargoQuantity(item) == originalQuantity;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int isRegisteredWarehouseCommodity(object user,
    string itemBlueprint)
{
    int ret = 0;
    object tradingService = getService("trading");
    if (objectp(user) && stringp(itemBlueprint) &&
        objectp(tradingService) &&
        tradingService->isValidTradingItem(itemBlueprint))
    {
        object item = load_object(itemBlueprint);
        ret = objectp(item) &&
            member(inherit_list(item), "/lib/items/material.c") > -1;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int isPersonalWarehouseCommodity(object user, object item)
{
    int ret = 0;
    if (objectp(user) && objectp(item) &&
        function_exists("query", item))
    {
        string blueprint = personalItemBlueprintPath(item);
        ret = isRegisteredWarehouseCommodity(user, blueprint) &&
            member(inherit_list(item), "/lib/items/material.c") > -1 &&
            !item->query("unique") && !item->query("quest item") &&
            !item->query("no trade") && !item->query("no sell") &&
            !item->query("undroppable") && !item->query("ungettable");
    }
    return ret;
}

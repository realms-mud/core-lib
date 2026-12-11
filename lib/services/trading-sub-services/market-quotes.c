//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getCombinedCapacityCache(object user, object port)
{
    mapping ret = ([
        "has capacity": 0,
        "max capacity": 0,
        "vehicle capacity": 0,
        "warehouse capacity": 0
    ]);
    int capacity = 0;
    object *vehicles = user->getVehiclesAtLocation(port->getPortName());
    foreach (object vehicle in vehicles)
    {
        if (objectp(vehicle))
        {
            capacity += vehicle->getFreeSpace();
        }
    }
    ret["has capacity"] = capacity > 0;
    ret["max capacity"] = capacity;
    ret["vehicle capacity"] = capacity;
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canBuy(object user, object port, string item)
{
    mapping cache = this_object()->getCombinedCapacityCache(user, port);
    int price = port->getItemPrice(item);
    return price > 0 &&
        this_object()->getTradingCash(user) >= price &&
        cache["has capacity"];
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getMaxBuyQuantity(object user, object port, string item)
{
    mapping cache = this_object()->getCombinedCapacityCache(user, port);
    int price = port->getItemPrice(item);
    int affordable = price > 0 ?
        this_object()->getTradingCash(user) / price : 0;
    int capacity = cache["max capacity"];
    int ret = affordable;
    if (capacity > 0 && capacity < affordable)
    {
        ret = capacity;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int getSellStock(object user, object port, string item)
{
    int ret = 0;
    foreach (object vehicle in
        user->getVehiclesAtLocation(port->getPortName()))
    {
        if (objectp(vehicle))
        {
            ret += vehicle->getCargoQuantity(item);
        }
    }
    if (function_exists("getWarehouseAtPort", user))
    {
        object warehouse = user->getWarehouseAtPort(port);
        if (objectp(warehouse))
        {
            ret += warehouse->getCargoQuantity(item);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int canSell(object user, object port, string item)
{
    return getSellStock(user, port, item) > 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getMaxSellQuantity(object user, object port, string item)
{
    return getSellStock(user, port, item);
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping previewLocalMarketOrder(object port, string item,
    int quantity, string action)
{
    mapping ret = ([]);
    if (objectp(port) &&
        function_exists("previewLocalMarketOrder", port))
    {
        ret = port->previewLocalMarketOrder(item, quantity, action);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping quoteLocalMarketOrder(object port, string item,
    int quantity, string action)
{
    mapping ret = ([]);
    if (objectp(port) && function_exists("quoteLocalMarketOrder", port))
    {
        ret = port->quoteLocalMarketOrder(item, quantity, action);
    }
    return ret;
}

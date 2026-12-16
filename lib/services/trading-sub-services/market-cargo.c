//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask int maxExecutableLocalSaleQuantity(object port, string item,
    int available)
{
    int ret = 0;
    int low = 1;
    int high = available;

    while (low <= high)
    {
        int quantity = low + (high - low) / 2;
        mapping quote = port->previewLocalMarketOrder(item, quantity, "sell");
        if (mappingp(quote) && quote["valid"])
        {
            ret = quantity;
            low = quantity + 1;
        }
        else
        {
            high = quantity - 1;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void addCargoSourceForSale(mapping cargo, mapping inventory,
    object source, string sourceName, string sourceType, object port,
    mapping marketRemaining)
{
    if (mappingp(inventory))
    {
        foreach (string item, int available in inventory)
        {
            int quantity = available;
            if (port->hasLocalMarket() &&
                !port->supportsLocalMarketItem(item))
            {
                quantity = 0;
            }
            if (port->hasLocalMarket() &&
                !member(marketRemaining, item))
            {
                marketRemaining[item] = maxExecutableLocalSaleQuantity(port,
                    item, port->getLocalMarketCapacity(item));
            }
            if (port->hasLocalMarket() &&
                quantity > marketRemaining[item])
            {
                quantity = marketRemaining[item];
            }

            if (quantity > 0)
            {
                object itemObject = load_object(item);
                if (objectp(itemObject))
                {
                    int price = port->hasLocalMarket() ? 0 :
                        port->getItemPrice(item);
                    if (!member(cargo, item))
                    {
                        cargo[item] = ([
                            "item name": itemObject->query("name"),
                            "item path": item,
                            "price": price,
                            "total quantity": 0,
                            "total value": 0,
                            "sources": ([])
                        ]);
                    }
                    cargo[item]["sources"][sourceName] = ([
                        "object": source,
                        "quantity": quantity,
                        "value": 0,
                        "type": sourceType
                    ]);
                    cargo[item]["total quantity"] += quantity;
                    if (!port->hasLocalMarket())
                    {
                        cargo[item]["total value"] += price * quantity;
                    }
                    else
                    {
                        marketRemaining[item] -= quantity;
                    }
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
private nomask void updateLocalMarketSaleQuotes(mapping cargo, object port)
{
    if (port->hasLocalMarket())
    {
        foreach (string item, mapping itemData in cargo)
        {
            mapping quote = port->previewLocalMarketOrder(item,
                itemData["total quantity"], "sell");
            if (mappingp(quote) && quote["valid"])
            {
                itemData["price"] = quote["average unit price"];
                itemData["total value"] = quote["total"];
            }
            else
            {
                m_delete(cargo, item);
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public mapping getCargoForSale(object trader, object port)
{
    mapping cargo = ([]);
    mapping marketRemaining = ([]);

    if (trader && port && port->isPort())
    {
        string portName = port->getPortName();
        object *vehicles = ({});
        if (function_exists("getVehicles", trader))
        {
            vehicles = filter(trader->getVehicles(),
                (: objectp($1) && $1->getLocation() == $2 :), portName);
        }

        foreach (object vehicle in vehicles)
        {
            if (objectp(vehicle) &&
                function_exists("getCargo", vehicle))
            {
                addCargoSourceForSale(cargo, vehicle->getCargo(), vehicle,
                    vehicle->query("name") || vehicle->query("vehicle type"),
                    "vehicle", port, marketRemaining);
            }
        }

        if (!port->hasLocalMarket() &&
            function_exists("getWarehouseAtPort", trader))
        {
            object warehouse = trader->getWarehouseAtPort(port);
            if (objectp(warehouse) &&
                function_exists("getCargo", warehouse))
            {
                addCargoSourceForSale(cargo, warehouse->getCargo(),
                    warehouse, "Warehouse", "warehouse", port,
                    marketRemaining);
            }
        }
        updateLocalMarketSaleQuotes(cargo, port);
    }
    return cargo;
}

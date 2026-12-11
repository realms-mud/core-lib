//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask void addCargoSourceForSale(mapping cargo, mapping inventory,
    object source, string sourceName, string sourceType, object port)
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
                quantity > port->getLocalMarketCapacity(item))
            {
                quantity = port->getLocalMarketCapacity(item);
            }

            if (quantity > 0)
            {
                object itemObject = load_object(item);
                if (objectp(itemObject))
                {
                    int price = port->getItemPrice(item);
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
                        "value": price * quantity,
                        "type": sourceType
                    ]);
                    cargo[item]["total quantity"] += quantity;
                    cargo[item]["total value"] += price * quantity;
                }
            }
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
public mapping getCargoForSale(object trader, object port)
{
    mapping cargo = ([]);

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
                    vehicle->query("name") ||
                        vehicle->query("vehicle type"), "vehicle", port);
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
                    warehouse, "Warehouse", "warehouse", port);
            }
        }
    }
    return cargo;
}

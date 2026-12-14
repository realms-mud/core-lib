//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private string validateOrderRequest(object user, object port, string item,
    mapping allocationMap, string action)
{
    string ret = 0;
    if (!objectp(user) || !objectp(port) ||
        !function_exists("isPort", port) || !port->isPort() ||
        !stringp(item) || !sizeof(item) || !mappingp(allocationMap) ||
        !sizeof(allocationMap) ||
        !function_exists("getVehiclesAtLocation", user))
    {
        ret = action == "buy" ? "The purchase request is no longer valid." :
            "The sale request is no longer valid.";
    }
    else if (function_exists("hasLocalMarket", port) &&
        port->hasLocalMarket())
    {
        ret = action == "buy" ?
            "Use a current local market quote to buy here." :
            "Use a current local market quote to sell here.";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string validateOrderPrice(object port, string item, int pricePerUnit,
    string action)
{
    string ret = 0;
    int currentPrice = port->getItemPrice(item);
    if (currentPrice <= 0)
    {
        ret = action == "buy" ?
            "This item is not currently available for trade." :
            "This item is not currently accepted for trade.";
    }
    else if (currentPrice != pricePerUnit)
    {
        ret = "The quoted price changed. Review the refreshed offer before "
            "retrying.";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int vehicleLockedByJourney(object user, object vehicle)
{
    object travel = getService("travel");
    return objectp(travel) &&
        travel->isVehicleOnPendingJourney(user, vehicle);
}

/////////////////////////////////////////////////////////////////////////////
private mapping buildBuyOrderPlan(object user, object port, string item,
    mapping allocationMap, int price)
{
    mapping ret = ([ "failure": 0, "applications": ({}), "units": 0,
        "total": 0 ]);
    object *vehicles = user->getVehiclesAtLocation(port->getPortName());
    foreach (string targetName in m_indices(allocationMap))
    {
        mapping entry = allocationMap[targetName];
        object target = mappingp(entry) ? entry["object"] : 0;
        int quantity = mappingp(entry) ? entry["quantity"] : 0;
        if (!objectp(target) || member(vehicles, target) < 0 ||
            vehicleLockedByJourney(user, target) ||
            quantity <= 0 || !function_exists("getFreeSpace", target) ||
            !function_exists("addCargo", target))
        {
            ret["failure"] = sprintf("The destination '%s' is no longer "
                "available at this port.", targetName);
        }
        else if (target->getFreeSpace() < quantity)
        {
            ret["failure"] = sprintf("%s no longer has room for %d units.",
                targetName, quantity);
        }
        else
        {
            ret["units"] += quantity;
            ret["total"] += quantity * price;
            ret["applications"] += ({ ([
                "target": target,
                "quantity": quantity
            ]) });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping buildSellOrderPlan(object user, object port, string item,
    mapping allocationMap, int price)
{
    mapping ret = ([ "failure": 0, "applications": ({}), "units": 0,
        "total": 0 ]);
    object *vehicles = user->getVehiclesAtLocation(port->getPortName());
    foreach (string targetName in m_indices(allocationMap))
    {
        mapping entry = allocationMap[targetName];
        object target = mappingp(entry) ? entry["object"] : 0;
        int quantity = mappingp(entry) ? entry["quantity"] : 0;
        if (!objectp(target) || member(vehicles, target) < 0 ||
            vehicleLockedByJourney(user, target) ||
            quantity <= 0 ||
            !function_exists("getCargoQuantity", target) ||
            !function_exists("removeCargo", target) ||
            !function_exists("addCargo", target))
        {
            ret["failure"] = sprintf("The source '%s' is no longer available "
                "at this port.", targetName);
        }
        else if (target->getCargoQuantity(item) < quantity)
        {
            ret["failure"] = sprintf("%s no longer has %d units to sell.",
                targetName, quantity);
        }
        else
        {
            ret["units"] += quantity;
            ret["total"] += quantity * price;
            ret["applications"] += ({ ([
                "target": target,
                "quantity": quantity
            ]) });
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping prepareBuyOrder(object user, object port, string item,
    mapping allocationMap, int pricePerUnit)
{
    mapping ret = ([ "failure": validateOrderRequest(user, port, item,
        allocationMap, "buy") ]);
    if (!stringp(ret["failure"]))
    {
        ret["failure"] = validateOrderPrice(port, item, pricePerUnit, "buy");
    }
    if (!stringp(ret["failure"]))
    {
        ret = buildBuyOrderPlan(user, port, item, allocationMap,
            pricePerUnit);
        if (!stringp(ret["failure"]) &&
            this_object()->getTradingCash(user) < ret["total"])
        {
            ret["failure"] = "You no longer have enough gold for this "
                "purchase.";
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private mapping prepareSellOrder(object user, object port, string item,
    mapping allocationMap, int pricePerUnit)
{
    mapping ret = ([ "failure": validateOrderRequest(user, port, item,
        allocationMap, "sell") ]);
    if (!stringp(ret["failure"]))
    {
        ret["failure"] = validateOrderPrice(port, item, pricePerUnit, "sell");
    }
    if (!stringp(ret["failure"]))
    {
        ret = buildSellOrderPlan(user, port, item, allocationMap,
            pricePerUnit);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int applyBuyOrder(string item, mapping *applications)
{
    int ret = 1;
    int applied = 0;
    foreach (mapping application in applications)
    {
        if (ret)
        {
            object target = application["target"];
            if (target->addCargo(item, application["quantity"]))
            {
                applied++;
            }
            else
            {
                ret = 0;
            }
        }
    }
    if (!ret)
    {
        for (int i = 0; i < applied; i++)
        {
            object target = applications[i]["target"];
            target->removeCargo(item, applications[i]["quantity"]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int applySellOrder(string item, mapping *applications)
{
    int ret = 1;
    int removed = 0;
    foreach (mapping application in applications)
    {
        if (ret)
        {
            object target = application["target"];
            if (target->removeCargo(item, application["quantity"]))
            {
                removed++;
            }
            else
            {
                ret = 0;
            }
        }
    }
    if (!ret)
    {
        for (int i = 0; i < removed; i++)
        {
            object target = applications[i]["target"];
            target->addCargo(item, applications[i]["quantity"]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int executeNonLocalTradeOrder(object user, object port, string item,
    mapping allocationMap, int pricePerUnit, string action)
{
    int ret = 0;
    string color = objectp(user) ? user->colorConfiguration() : "none";
    mapping plan = action == "buy" ?
        prepareBuyOrder(user, port, item, allocationMap, pricePerUnit) :
        prepareSellOrder(user, port, item, allocationMap, pricePerUnit);
    if (!stringp(plan["failure"]))
    {
        int applied = action == "buy" ?
            applyBuyOrder(item, plan["applications"]) :
            applySellOrder(item, plan["applications"]);
        if (applied)
        {
            user->addCash(action == "buy" ? -plan["total"] : plan["total"]);
            this_object()->addTradingExperience(user, plan["units"]);
            ret = 1;
        }
        else
        {
            plan["failure"] = action == "buy" ?
                "The purchase could not be completed; no items or gold were "
                "transferred." :
                "The sale could not be completed; no items or gold were "
                "transferred.";
        }
    }
    if (!ret && objectp(user))
    {
        object config = getService("configuration");
        tell_object(user, config->decorate(plan["failure"], "failure",
            "selector", color));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int processBuy(object user, object port, string item,
    mapping allocationMap, int pricePerUnit)
{
    return executeNonLocalTradeOrder(user, port, item, allocationMap,
        pricePerUnit, "buy");
}

/////////////////////////////////////////////////////////////////////////////
public nomask int processSell(object user, object port, string item,
    mapping allocationMap, int pricePerUnit)
{
    return executeNonLocalTradeOrder(user, port, item, allocationMap,
        pricePerUnit, "sell");
}

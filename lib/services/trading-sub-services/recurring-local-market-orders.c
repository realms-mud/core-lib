//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

#define MAX_RECURRING_LOCAL_MARKET_ORDERS 16
#define MAX_RECURRING_LOCAL_MARKET_ORDER_QUANTITY 100

/////////////////////////////////////////////////////////////////////////////
private nomask int validRecurringLocalMarketOrderRequest(mapping order)
{
    int ret = mappingp(order) &&
        member(({ "buy", "sell" }), order["action"]) >= 0 &&
        stringp(order["commodity"]) && sizeof(order["commodity"]) > 0 &&
        sizeof(order["commodity"]) <= 256 &&
        intp(order["quantity"]) && order["quantity"] > 0 &&
        order["quantity"] <= MAX_RECURRING_LOCAL_MARKET_ORDER_QUANTITY &&
        intp(order["cadence"]) && order["cadence"] >= 60 &&
        order["cadence"] <= 604800 &&
        intp(order["unit price limit"]) &&
        order["unit price limit"] > 0 &&
        member(({ "all-or-nothing", "allow-partial" }),
            order["partial policy"]) >= 0;
    if (ret && order["action"] == "buy")
    {
        ret = intp(order["total spend cap"]) &&
            order["total spend cap"] > 0 &&
            intp(order["reserve stock"]) &&
            order["reserve stock"] == 0;
    }
    else if (ret)
    {
        ret = intp(order["total spend cap"]) &&
            order["total spend cap"] == 0 &&
            intp(order["reserve stock"]) &&
            order["reserve stock"] >= 0 &&
            order["reserve stock"] <= 1000000;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping getRecurringLocalMarketOrders(object user,
    string portName)
{
    mapping ret = ([]);
    if (objectp(user) &&
        function_exists("getRecurringLocalMarketOrders", user))
    {
        mapping orders = user->getRecurringLocalMarketOrders();
        foreach (string orderId, mapping order in orders)
        {
            if (mappingp(order) && stringp(order["port"]) &&
                (!stringp(portName) || !sizeof(portName) ||
                    lower_case(order["port"]) == lower_case(portName)))
            {
                ret[orderId] = order;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping createRecurringLocalMarketOrder(object user,
    object port, mapping request)
{
    mapping ret = ([ "success": 0, "reason": "The order is invalid." ]);
    object warehouseService = getService("warehouse");

    if (objectp(user) && objectp(port) &&
        function_exists("isPort", port) && port->isPort() &&
        function_exists("getPortName", port) &&
        function_exists("supportsLocalMarketItem", port) &&
        validRecurringLocalMarketOrderRequest(request) &&
        port->supportsLocalMarketItem(request["commodity"]))
    {
        string portName = port->getPortName();
        mapping lease = warehouseService->getWarehouseLeaseStatus(user,
            portName);
        mapping orders = this_object()->getRecurringLocalMarketOrders(user,
            "");
        if (!lease["active"])
        {
            ret["reason"] = "An active leased warehouse at this market is "
                "required.";
        }
        else if (sizeof(orders) >= MAX_RECURRING_LOCAL_MARKET_ORDERS)
        {
            ret["reason"] = "The maximum of 16 recurring market orders "
                "has been reached.";
        }
        else if (!function_exists("setRecurringLocalMarketOrder", user) ||
            !function_exists("removeRecurringLocalMarketOrder", user) ||
            !function_exists("persistTraderStateForService", user))
        {
            ret["reason"] = "The trading owner cannot save recurring "
                "orders.";
        }
        else
        {
            string orderId = sprintf("market-order-%d-%d", time(),
                random(1000000000));
            mapping order = request + ([
                "port": portName,
                "status": "active",
                "spent": 0,
                "next execution": time() + request["cadence"],
                "last result": "Waiting for its first scheduled execution."
            ]);
            if (user->setRecurringLocalMarketOrder(orderId, order) &&
                user->persistTraderStateForService())
            {
                ret["success"] = 1;
                ret["order id"] = orderId;
                ret["reason"] = "";
            }
            else
            {
                user->removeRecurringLocalMarketOrder(orderId);
                ret["reason"] = "The order could not be saved.";
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask mapping setRecurringLocalMarketOrderStatus(object user,
    object port, string orderId, string newStatus)
{
    mapping ret = ([ "success": 0, "reason": "The order was not found." ]);
    if (objectp(user) && objectp(port) &&
        member(({ "active", "paused", "cancelled" }), newStatus) >= 0 &&
        function_exists("getRecurringLocalMarketOrders", user) &&
        function_exists("setRecurringLocalMarketOrder", user) &&
        function_exists("removeRecurringLocalMarketOrder", user) &&
        function_exists("persistTraderStateForService", user))
    {
        mapping orders = user->getRecurringLocalMarketOrders();
        if (member(orders, orderId) && mappingp(orders[orderId]) &&
            lower_case(orders[orderId]["port"]) ==
                lower_case(port->getPortName()))
        {
            mapping original = orders[orderId];
            mapping lease = getService("warehouse")->
                getWarehouseLeaseStatus(user, port->getPortName());
            if (newStatus == "active" &&
                !lease["active"])
            {
                ret["reason"] = "Renew the warehouse lease before resuming "
                    "this order.";
            }
            else if (newStatus == "cancelled")
            {
                if (user->removeRecurringLocalMarketOrder(orderId) &&
                    user->persistTraderStateForService())
                {
                    ret["success"] = 1;
                    ret["reason"] = "";
                }
                else
                {
                    user->setRecurringLocalMarketOrder(orderId, original);
                    ret["reason"] = "The order cancellation could not be "
                        "saved.";
                }
            }
            else
            {
                mapping updated = original + ([]);
                updated["status"] = newStatus;
                if (newStatus == "active")
                {
                    updated["next execution"] =
                        time() + updated["cadence"];
                    updated["last result"] =
                        "Resumed; waiting for its next execution.";
                }
                if (user->setRecurringLocalMarketOrder(orderId, updated) &&
                    user->persistTraderStateForService())
                {
                    ret["success"] = 1;
                    ret["reason"] = "";
                }
                else
                {
                    user->setRecurringLocalMarketOrder(orderId, original);
                    ret["reason"] = "The order status could not be saved.";
                }
            }
        }
    }
    return ret;
}

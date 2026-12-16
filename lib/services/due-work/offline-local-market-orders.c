//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************

#define MAX_RECURRING_MARKET_ORDERS_PER_OWNER 8
#define MAX_RECURRING_MARKET_ORDER_QUANTITY 100
#define MAX_RECURRING_MARKET_ORDERS 16

/////////////////////////////////////////////////////////////////////////////
private nomask mixed copyRecurringMarketValue(mixed value)
{
    mixed ret = value;
    if (mappingp(value))
    {
        ret = ([]);
        foreach (mixed key, mixed entry in value)
        {
            ret[key] = copyRecurringMarketValue(entry);
        }
    }
    else if (pointerp(value))
    {
        ret = allocate(sizeof(value));
        for (int index = 0; index < sizeof(value); index++)
        {
            ret[index] = copyRecurringMarketValue(value[index]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int validRecurringMarketOrder(string orderId, mapping order)
{
    return stringp(orderId) && sizeof(orderId) > 0 &&
        sizeof(orderId) <= 80 && mappingp(order) &&
        stringp(order["port"]) && sizeof(order["port"]) > 0 &&
        sizeof(order["port"]) <= 128 &&
        stringp(order["commodity"]) && sizeof(order["commodity"]) > 0 &&
        sizeof(order["commodity"]) <= 256 &&
        member(({ "buy", "sell" }), order["action"]) >= 0 &&
        intp(order["quantity"]) && order["quantity"] > 0 &&
        order["quantity"] <= MAX_RECURRING_MARKET_ORDER_QUANTITY &&
        intp(order["cadence"]) && order["cadence"] >= 60 &&
        order["cadence"] <= 604800 &&
        intp(order["next execution"]) && order["next execution"] >= 0 &&
        intp(order["unit price limit"]) && order["unit price limit"] > 0 &&
        intp(order["total spend cap"]) &&
        (order["action"] == "buy" ?
            order["total spend cap"] > 0 :
            order["total spend cap"] == 0) &&
        intp(order["spent"]) && order["spent"] >= 0 &&
        (order["action"] == "buy" ?
            order["spent"] <= order["total spend cap"] :
            order["spent"] == 0) &&
        intp(order["reserve stock"]) && order["reserve stock"] >= 0 &&
        order["reserve stock"] <= 1000000 &&
        member(({ "all-or-nothing", "allow-partial" }),
            order["partial policy"]) >= 0 &&
        member(({ "active", "paused" }), order["status"]) >= 0;
}

/////////////////////////////////////////////////////////////////////////////
private nomask object findRecurringMarketPort(object *ports,
    string portName)
{
    object ret = 0;
    foreach (object port in ports)
    {
        if (objectp(port) && function_exists("isPort", port) &&
            port->isPort() && function_exists("getPortName", port) &&
            lower_case(port->getPortName()) == lower_case(portName))
        {
            ret = port;
            break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int recurringWarehouseUsedSpace(mapping warehouse)
{
    int ret = 0;
    if (mappingp(warehouse) && mappingp(warehouse["inventory"]))
    {
        foreach (string item, mixed quantity in warehouse["inventory"])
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
private nomask mapping findRecurringMarketFill(object port,
    mapping order, mapping warehouse, mapping company)
{
    mapping ret = ([ "quantity": 0, "quote": ([]), "failure": "" ]);
    int available = 0;
    int wanted = order["quantity"];

    if (order["action"] == "buy")
    {
        available = warehouse["capacity"] -
            recurringWarehouseUsedSpace(warehouse);
        if (available < wanted &&
            order["partial policy"] == "all-or-nothing")
        {
            ret["failure"] = "The leased warehouse has insufficient space.";
            wanted = 0;
        }
        else if (available < wanted)
        {
            wanted = available;
        }
        if (company["cash"] < 0 ||
            order["spent"] >= order["total spend cap"])
        {
            wanted = 0;
            ret["failure"] = "The order has reached its total spend cap.";
        }
    }
    else
    {
        int stock = member(warehouse["inventory"], order["commodity"]) &&
            intp(warehouse["inventory"][order["commodity"]]) ?
            warehouse["inventory"][order["commodity"]] : 0;
        available = stock - order["reserve stock"];
        if (available < wanted &&
            order["partial policy"] == "all-or-nothing")
        {
            ret["failure"] = "The warehouse reserve prevents a full sale.";
            wanted = 0;
        }
        else if (available < wanted)
        {
            wanted = available;
        }
    }

    for (int quantity = wanted; quantity > 0; quantity--)
    {
        mapping quote = port->previewLocalMarketOrder(order["commodity"],
            quantity, order["action"]);
        if (mappingp(quote) && quote["valid"])
        {
            int withinUnitLimit =
                order["action"] == "buy" ?
                    quote["last unit price"] <= order["unit price limit"] :
                    quote["last unit price"] >= order["unit price limit"];
            int withinSpendCap = order["action"] != "buy" ||
                (order["spent"] + quote["total"] <=
                    order["total spend cap"] &&
                    company["cash"] >= quote["total"]);

            if (withinUnitLimit && withinSpendCap)
            {
                ret["quantity"] = quantity;
                ret["quote"] = quote;
                ret["failure"] = "";
                break;
            }
            else if (!withinUnitLimit)
            {
                ret["failure"] = order["action"] == "buy" ?
                    "The market price exceeds the buy limit." :
                    "The market price is below the sell limit.";
            }
            else
            {
                ret["failure"] = company["cash"] < quote["total"] ?
                    "The company has insufficient available cash." :
                    "The order has reached its total spend cap.";
            }
        }
        else if (mappingp(quote) && stringp(quote["failure"]))
        {
            ret["failure"] = quote["failure"];
        }
        if (order["partial policy"] == "all-or-nothing")
        {
            break;
        }
    }

    if (!ret["quantity"] && !sizeof(ret["failure"]))
    {
        ret["failure"] = order["action"] == "buy" ?
            "The warehouse, market stock, or spend limit blocks this order." :
            "The reserve, market capacity, or budget blocks this order.";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask void recordRecurringMarketBlock(mapping order, int now,
    string reason)
{
    order["last result"] = sprintf("Blocked: %s", reason);
    order["next execution"] = now + order["cadence"];
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping commitRecurringMarketFill(mapping data,
    string orderId, mapping order, mapping quote, object port,
    object access, int now)
{
    mapping ret = ([ "settled": 0, "failure": "" ]);
    mapping staged = copyRecurringMarketValue(data);
    mapping stagedTrader = staged["trader"];
    mapping stagedCompany = stagedTrader["company"];
    mapping stagedOrders = stagedCompany["recurring local market orders"];
    mapping stagedOrder = stagedOrders[orderId];
    mapping stagedWarehouse =
        stagedCompany["warehouses"][stagedOrder["port"]];
    int quantity = quote["quantity"];
    int total = quote["total"];
    int newStock = stagedOrder["action"] == "buy" ?
        quote["stock"] - quantity : quote["stock"] + quantity;
    int newBudget = stagedOrder["action"] == "buy" ?
        quote["budget"] + total : quote["budget"] - total;
    string operationId = sprintf("recurring-market:%s:%s:%d",
        lower_case(staged["name"]), orderId, order["next execution"]);

    if (stagedOrder["action"] == "buy")
    {
        stagedCompany["cash"] -= total;
        stagedWarehouse["inventory"][stagedOrder["commodity"]] =
            (member(stagedWarehouse["inventory"],
                stagedOrder["commodity"]) ?
                stagedWarehouse["inventory"][stagedOrder["commodity"]] : 0)
            + quantity;
        stagedOrder["spent"] += total;
    }
    else
    {
        stagedWarehouse["inventory"][stagedOrder["commodity"]] -= quantity;
        if (stagedWarehouse["inventory"][stagedOrder["commodity"]] <= 0)
        {
            m_delete(stagedWarehouse["inventory"],
                stagedOrder["commodity"]);
        }
        stagedCompany["cash"] += total;
    }
    stagedOrder["last operation id"] = operationId;
    stagedOrder["last execution"] = now;
    stagedOrder["last result"] = sprintf("Filled %d units for %d gold.",
        quantity, total);
    stagedOrder["next execution"] = now + stagedOrder["cadence"];
    stagedOrders[orderId] = stagedOrder;
    stagedCompany["warehouses"][stagedOrder["port"]] = stagedWarehouse;

    mapping settlement =
        access->settleRecurringLocalMarketOrderForDueWork(staged,
            stagedOrder["port"], stagedOrder["commodity"], operationId,
            stagedOrder["action"], quantity, total, quote["revision"],
            quote["stock"], quote["budget"], quote["target"], newStock,
            newBudget);

    if (mappingp(settlement) && settlement["settled"] &&
        intp(settlement["runtime domain revision"]))
    {
        staged["runtime domain revision"] =
            settlement["runtime domain revision"];
        data["trader"] = staged["trader"];
        data["runtime domain revision"] =
            staged["runtime domain revision"];
        mapping applied = settlement + ([
            "item": stagedOrder["commodity"],
            "port": stagedOrder["port"]
        ]);
        if (!port->applyLocalMarketSettlement(applied))
        {
            raise_error(sprintf("Committed recurring market order %s could "
                "not update the market runtime state.\n", operationId));
        }
        ret["settled"] = 1;
    }
    else
    {
        ret["failure"] = "The market or owner snapshot changed before "
            "settlement; the order will retry on its next cadence.";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask mapping processOfflineRecurringLocalMarketOrders(
    mapping data, object *ports, object access, int now)
{
    mapping ret = ([
        "changed": 0,
        "processed": 0,
        "atomic committed": 0,
        "needs save": 0
    ]);

    if (mappingp(data) && mappingp(data["trader"]) &&
        mappingp(data["trader"]["company"]) &&
        mappingp(data["trader"]["company"]
            ["recurring local market orders"]))
    {
        mapping company = data["trader"]["company"];
        mapping orders = company["recurring local market orders"];
        string *orderIds = sort_array(m_indices(orders),
            (: $1 < $2 :));
        int handled = 0;

        if (sizeof(orders) > MAX_RECURRING_MARKET_ORDERS)
        {
            raise_error("Recurring local market order limit was exceeded.\n");
        }
        foreach (string orderId in orderIds)
        {
            mapping order = orders[orderId];
            if (!validRecurringMarketOrder(orderId, order))
            {
                raise_error(sprintf("Recurring local market order %O is "
                    "invalid in the owner snapshot.\n", orderId));
            }
            if (handled < MAX_RECURRING_MARKET_ORDERS_PER_OWNER &&
                order["status"] == "active" &&
                order["next execution"] <= now)
            {
                object port = findRecurringMarketPort(ports,
                    order["port"]);
                mapping warehouse =
                    mappingp(company["warehouses"]) &&
                    member(company["warehouses"], order["port"]) ?
                    company["warehouses"][order["port"]] : ([]);

                handled++;
                ret["processed"]++;
                if (!objectp(port) ||
                    !function_exists("previewLocalMarketOrder", port) ||
                    !function_exists("supportsLocalMarketItem", port) ||
                    !port->supportsLocalMarketItem(order["commodity"]))
                {
                    recordRecurringMarketBlock(order, now,
                        "the configured local market is unavailable.");
                    ret["changed"] = 1;
                    ret["needs save"] = 1;
                }
                else if (!mappingp(warehouse) ||
                    !intp(warehouse["capacity"]) ||
                    !mappingp(warehouse["inventory"]) ||
                    !intp(warehouse["rent paid"]) ||
                    warehouse["rent paid"] <= now)
                {
                    order["status"] = "paused";
                    order["last result"] = "Paused: the warehouse lease "
                        "has expired or is unavailable.";
                    ret["changed"] = 1;
                    ret["needs save"] = 1;
                }
                else if (!intp(company["cash"]))
                {
                    raise_error(sprintf("Recurring market owner %s has "
                        "invalid cash state.\n", data["name"]));
                }
                else if (order["action"] == "buy" &&
                    order["spent"] >= order["total spend cap"])
                {
                    order["status"] = "paused";
                    order["last result"] = "Paused: total spend cap reached.";
                    ret["changed"] = 1;
                    ret["needs save"] = 1;
                }
                else
                {
                    mapping fill = findRecurringMarketFill(port, order,
                        warehouse, company);
                    if (fill["quantity"] > 0)
                    {
                        mapping committed = commitRecurringMarketFill(data,
                            orderId, order, fill["quote"], port, access,
                            now);
                        if (committed["settled"])
                        {
                            company = data["trader"]["company"];
                            orders =
                                company["recurring local market orders"];
                            ret["atomic committed"] = 1;
                            ret["needs save"] = 0;
                            ret["changed"] = 1;
                        }
                        else
                        {
                            recordRecurringMarketBlock(order, now,
                                committed["failure"]);
                            ret["changed"] = 1;
                            ret["needs save"] = 1;
                        }
                    }
                    else
                    {
                        recordRecurringMarketBlock(order, now,
                            fill["failure"]);
                        ret["changed"] = 1;
                        ret["needs save"] = 1;
                    }
                }
            }
        }
    }
    return ret;
}

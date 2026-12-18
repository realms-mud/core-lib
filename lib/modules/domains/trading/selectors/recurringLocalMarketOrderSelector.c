//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private object Port;
private string Phase = "list";
private string Action;
private string Commodity;
private string PartialPolicy;
private int Quantity;
private int Cadence;
private int UnitPriceLimit;
private int TotalSpendCap;
private int ReserveStock;

/////////////////////////////////////////////////////////////////////////////
public void setPort(object port)
{
    Port = port;
}

/////////////////////////////////////////////////////////////////////////////
private void addChoice(int counter, string name, string type,
    string description, mixed value)
{
    Data[to_string(counter)] = ([
        "name": name,
        "type": type,
        "value": value,
        "description": description,
        "canShow": 1
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private nomask string recurringOrderSchedule(mapping order)
{
    string ret = "Paused; resume to retry.";
    if (mappingp(order) && order["status"] == "active" &&
        intp(order["next execution"]))
    {
        int seconds = order["next execution"] - time();
        ret = seconds <= 0 ?
            "Due on the next production pass." :
            sprintf("Next attempt in %d minute(s).",
                (seconds + 59) / 60);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void setupOrderList()
{
    object trading = getService("trading");
    object warehouse = getService("warehouse");
    mapping orders = trading->getRecurringLocalMarketOrders(User,
        Port->getPortName());
    mapping lease = warehouse->getWarehouseLeaseStatus(User,
        Port->getPortName());
    int canCreate = lease["active"] && Port->hasLocalMarket();
    int counter = 1;

    Description = sprintf("Recurring local-market orders at %s. Orders "
        "use only your leased warehouse here; no vehicles are sourced. "
        "Missed cadence intervals are skipped; blocked active orders retry "
        "at their next cadence. Lease-expired orders require manual resume.",
        Port->getPortName());
    addChoice(counter, "Create a recurring market order", "create",
        "Choose a buy or sell rule for this local market.",
        canCreate);
    Data[to_string(counter++)]["canShow"] = canCreate;
    foreach (string orderId in sort_array(m_indices(orders),
        (: $1 < $2 :)))
    {
        mapping order = orders[orderId];
        string state = order["status"] == "active" ? "Pause" : "Resume";
        string lastResult = stringp(order["last result"]) ?
            order["last result"] : "No execution recorded.";
        addChoice(counter++, sprintf("%s %s order %s", state,
            capitalize(order["action"]), orderId),
            order["status"] == "active" ? "pause" : "resume",
            sprintf("%s %s, up to %d units every %d seconds. %s Last "
                "result: %s", capitalize(order["action"]),
                order["commodity"], order["quantity"], order["cadence"],
                recurringOrderSchedule(order), lastResult), orderId);
        addChoice(counter++, sprintf("Cancel order %s", orderId),
            "cancel", "Permanently remove this recurring order.", orderId);
    }
    addChoice(counter, "Return to Port Menu", "exit",
        "Return to the port action menu.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private void setupActionChoices()
{
    Description = "Choose which explicit action this order will repeat.";
    addChoice(1, "Buy into the leased warehouse", "action",
        "Purchase only when the local market price and spend cap allow it.",
        "buy");
    addChoice(2, "Sell from the leased warehouse", "action",
        "Sell only stock above your explicit warehouse reserve.",
        "sell");
    addChoice(3, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private void setupCommodityChoices()
{
    string *items = sort_array(Port->getLocalMarketItems(),
        (: $1 < $2 :));
    int counter = 1;
    Description = "Choose a commodity explicitly traded at this market.";
    foreach (string item in items)
    {
        addChoice(counter++, item, "commodity", item, item);
    }
    addChoice(counter, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private void setupQuantityChoices()
{
    int counter = 1;
    Description = "Choose the maximum quantity for each execution "
        "(absolute bound: 100 units).";
    foreach (int quantity in ({ 1, 5, 10, 25, 50, 100 }))
    {
        addChoice(counter++, sprintf("%d units", quantity), "quantity",
            "Never execute more than this quantity per cadence.",
            quantity);
    }
    addChoice(counter, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private void setupCadenceChoices()
{
    Description = "Choose the recurring execution cadence.";
    addChoice(1, "Every 1 hour", "cadence",
        "Run no more often than once per hour.", 3600);
    addChoice(2, "Every 6 hours", "cadence",
        "Run no more often than once per six hours.", 21600);
    addChoice(3, "Every 1 day", "cadence",
        "Run no more often than once per day.", 86400);
    addChoice(4, "Every 7 days", "cadence",
        "Run no more often than once per seven days.", 604800);
    addChoice(5, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private void setupPartialPolicyChoices()
{
    Description = "Choose exactly how stock, capacity, cash, and market "
        "availability blockers are handled.";
    addChoice(1, "All-or-nothing", "policy",
        "Execute the full per-run quantity or do nothing.", "all-or-nothing");
    addChoice(2, "Allow partial", "policy",
        "Execute the largest quantity that satisfies every limit.",
        "allow-partial");
    addChoice(3, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private int referenceUnitPrice()
{
    int ret = Port->getItemPrice(Commodity);
    mapping preview = Port->previewLocalMarketOrder(Commodity, 1, Action);
    if (mappingp(preview) && preview["valid"] &&
        intp(preview["last unit price"]))
    {
        ret = preview["last unit price"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private void setupPriceLimitChoices()
{
    int reference = referenceUnitPrice();
    int counter = 1;
    Description = Action == "buy" ?
        "Set the maximum marginal unit price in gold. A higher later market "
        "price blocks the order." :
        "Set the minimum marginal unit price in gold. A lower later market "
        "price blocks the order.";
    if (Action == "buy")
    {
        foreach (int factor in ({ 100, 125, 150, 200 }))
        {
            int limit = (reference * factor + 99) / 100;
            addChoice(counter++, sprintf("Maximum %d gold per unit", limit),
                "price limit", "Explicit buy unit-price ceiling.", limit);
        }
    }
    else
    {
        foreach (int factor in ({ 50, 75, 100, 125 }))
        {
            int limit = reference * factor / 100;
            if (limit < 1)
            {
                limit = 1;
            }
            addChoice(counter++, sprintf("Minimum %d gold per unit", limit),
                "price limit", "Explicit sell unit-price floor.", limit);
        }
    }
    addChoice(counter, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private void setupBuySpendCapChoices()
{
    int reference = referenceUnitPrice() * Quantity;
    Description = "Set the cumulative maximum gold this buy order may "
        "spend over its lifetime.";
    addChoice(1, sprintf("Spend cap %d gold", reference * 5), "spend cap",
        "The order stops buying when total spend reaches this cap.",
        reference * 5);
    addChoice(2, sprintf("Spend cap %d gold", reference * 20), "spend cap",
        "The order stops buying when total spend reaches this cap.",
        reference * 20);
    addChoice(3, sprintf("Spend cap %d gold", reference * 50), "spend cap",
        "The order stops buying when total spend reaches this cap.",
        reference * 50);
    addChoice(4, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private void setupSellReserveChoices()
{
    Description = "Choose the minimum number of units to keep in your "
        "leased warehouse.";
    int counter = 1;
    foreach (int reserve in ({ 0, 1, 5, 10, 25 }))
    {
        addChoice(counter++, sprintf("Keep at least %d units", reserve),
            "reserve", "Stock at or below this reserve is never sold.",
            reserve);
    }
    addChoice(counter, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
private void setupConfirmation()
{
    Description = sprintf("Review this recurring %s order at %s: %d units "
        "maximum every %d seconds, %s, with %s %d gold per unit.%s",
        Action, Port->getPortName(), Quantity, Cadence, PartialPolicy,
        Action == "buy" ? "a maximum of" : "a minimum of",
        UnitPriceLimit,
        Action == "buy" ?
            sprintf(" Total spend cap: %d gold.", TotalSpendCap) :
            sprintf(" Warehouse reserve: %d units.", ReserveStock));
    addChoice(1, "Create this recurring order", "confirm",
        "Save and activate the reviewed order.", 1);
    addChoice(2, "Cancel order creation", "back",
        "Return to the recurring market order list.", 0);
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 0;
    AllowAbort = 1;
    Description = "Recurring Local-Market Orders";
    Type = "Recurring Local-Market Orders";
    Data = ([]);
    Phase = "list";
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    Data = ([]);
    if (Phase == "list")
    {
        setupOrderList();
    }
    else if (Phase == "action")
    {
        setupActionChoices();
    }
    else if (Phase == "commodity")
    {
        setupCommodityChoices();
    }
    else if (Phase == "quantity")
    {
        setupQuantityChoices();
    }
    else if (Phase == "cadence")
    {
        setupCadenceChoices();
    }
    else if (Phase == "policy")
    {
        setupPartialPolicyChoices();
    }
    else if (Phase == "price limit")
    {
        setupPriceLimitChoices();
    }
    else if (Phase == "buy spend cap")
    {
        setupBuySpendCapChoices();
    }
    else if (Phase == "sell reserve")
    {
        setupSellReserveChoices();
    }
    else if (Phase == "confirm")
    {
        setupConfirmation();
    }
}

/////////////////////////////////////////////////////////////////////////////
private void beginOrderCreation()
{
    Phase = "action";
    setUpUserForSelection();
}

/////////////////////////////////////////////////////////////////////////////
private void saveNewOrder()
{
    mapping request = ([
        "action": Action,
        "commodity": Commodity,
        "quantity": Quantity,
        "cadence": Cadence,
        "partial policy": PartialPolicy,
        "unit price limit": UnitPriceLimit,
        "total spend cap": TotalSpendCap,
        "reserve stock": ReserveStock
    ]);
    mapping result = getService("trading")->
        createRecurringLocalMarketOrder(User, Port, request);
    if (result["success"])
    {
        tell_object(User, sprintf("Recurring local-market order %s is "
            "active at %s.\n", result["order id"], Port->getPortName()));
    }
    else
    {
        tell_object(User, sprintf("Recurring order could not be created: "
            "%s\n", result["reason"]));
    }
    Phase = "list";
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;
    if (User && selection == "abort")
    {
        ret = 1;
    }
    else if (User && member(Data, selection) && Data[selection]["canShow"])
    {
        string type = Data[selection]["type"];
        mixed value = Data[selection]["value"];
        if (Phase == "list")
        {
            if (type == "exit")
            {
                ret = 1;
            }
            else if (type == "create" && value)
            {
                beginOrderCreation();
            }
            else if (type == "pause" || type == "resume" ||
                type == "cancel")
            {
                mapping result = getService("trading")->
                    setRecurringLocalMarketOrderStatus(User, Port, value,
                        type == "pause" ? "paused" :
                            (type == "resume" ? "active" : "cancelled"));
                tell_object(User, result["success"] ?
                    "Recurring order updated.\n" :
                    sprintf("Recurring order update failed: %s\n",
                        result["reason"]));
                setUpUserForSelection();
            }
        }
        else if (type == "back")
        {
            Phase = "list";
            setUpUserForSelection();
        }
        else if (type == "action")
        {
            Action = value;
            Phase = "commodity";
            setUpUserForSelection();
        }
        else if (type == "commodity")
        {
            Commodity = value;
            Phase = "quantity";
            setUpUserForSelection();
        }
        else if (type == "quantity")
        {
            Quantity = value;
            Phase = "cadence";
            setUpUserForSelection();
        }
        else if (type == "cadence")
        {
            Cadence = value;
            Phase = "policy";
            setUpUserForSelection();
        }
        else if (type == "policy")
        {
            PartialPolicy = value;
            Phase = "price limit";
            setUpUserForSelection();
        }
        else if (type == "price limit")
        {
            UnitPriceLimit = value;
            Phase = Action == "buy" ? "buy spend cap" : "sell reserve";
            setUpUserForSelection();
        }
        else if (type == "spend cap")
        {
            TotalSpendCap = value;
            ReserveStock = 0;
            Phase = "confirm";
            setUpUserForSelection();
        }
        else if (type == "reserve")
        {
            ReserveStock = value;
            TotalSpendCap = 0;
            Phase = "confirm";
            setUpUserForSelection();
        }
        else if (type == "confirm")
        {
            saveNewOrder();
            setUpUserForSelection();
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected string choiceFormatter(string choice)
{
    string displayType = Data[choice]["canShow"] ?
        "choice enabled" : "choice disabled";
    return sprintf("%s[%s]%s - %s%s",
        (NumColumns < 3) ? "    " : "",
        configuration->decorate("%s", "number", "selector",
            colorConfiguration),
        padSelectionDisplay(choice),
        configuration->decorate("%-30s", displayType, "selector",
            colorConfiguration),
        displayDetails(choice));
}

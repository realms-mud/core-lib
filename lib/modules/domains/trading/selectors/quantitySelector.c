//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/core/baseSelector.c";

private string itemPath;
private int pricePerUnit;
private string action; // "buy" or "sell"
private object Port;
private mapping targets = ([]); // name -> ([ "object": obj, "maxQuantity": int ])
private mapping allocations = ([]); // name -> quantity
private string *targetOrder = ({});
private int selectingTarget = 1;
private string currentTarget = 0;
private int awaitingQuantity = 0;
private int awaitingCustomQuantity = 0;
private int singleSource = 0;
private int transactionWasSuccessful = 0;
private int confirming = 0;
private int pendingTotal = 0;
private string pendingQuoteId = 0;
private mapping pendingMarketQuote = 0;

/////////////////////////////////////////////////////////////////////////////
public nomask void setItem(string item)
{
    itemPath = item;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setPrice(int price)
{
    pricePerUnit = price;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setAction(string act)
{
    action = act;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setPort(object port)
{
    Port = port;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setTargets(mapping t)
{
    targets = t;
    targetOrder = m_indices(targets);
    allocations = ([]);
    selectingTarget = 1;
    currentTarget = 0;
    awaitingQuantity = 0;
    awaitingCustomQuantity = 0;
    confirming = 0;
    pendingTotal = 0;
    pendingQuoteId = 0;
    pendingMarketQuote = 0;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void setSingleSource(int value)
{
    singleSource = value;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string localMarketQuoteFailure(int quantity)
{
    string ret = "The market cannot quote that total quantity.";
    mapping preview = getService("trading")->previewLocalMarketOrder(
        Port, itemPath, quantity, action);
    if (mappingp(preview) && stringp(preview["failure"]))
    {
        ret = preview["failure"];
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int executeTransaction(mapping allocationMap, string quoteId)
{
    int ret = 0;
    object tradingService = getService("trading");
    if (Port->hasLocalMarket() &&
        Port->supportsLocalMarketItem(itemPath))
    {
        if (stringp(quoteId) && sizeof(quoteId))
        {
            ret = tradingService->processLocalMarketOrder(User, Port,
                quoteId, allocationMap);
        }
        else
        {
            int quantity = 0;
            foreach (mapping allocation in m_values(allocationMap))
            {
                if (mappingp(allocation))
                {
                    quantity += to_int(allocation["quantity"]);
                }
            }
            tell_object(User, configuration->decorate(
                localMarketQuoteFailure(quantity), "failure", "selector",
                User->colorConfiguration()));
        }
    }
    else if (action == "buy")
    {
        ret = tradingService->processBuy(User, Port, itemPath, allocationMap,
            pricePerUnit);
    }
    else if (action == "sell")
    {
        ret = tradingService->processSell(User, Port, itemPath, allocationMap,
            pricePerUnit);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int transactionSucceeded()
{
    return transactionWasSuccessful;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int getCompletedQuantity()
{
    int ret = 0;
    if (transactionWasSuccessful && mappingp(allocations))
    {
        foreach (int quantity in m_values(allocations))
        {
            ret += quantity;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask int totalAllocatedQuantity()
{
    int ret = 0;
    foreach (int quantity in m_values(allocations))
    {
        ret += quantity;
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask mapping buildAllocationMap()
{
    mapping ret = ([]);
    foreach (string targetName, int quantity in allocations)
    {
        if (quantity > 0 && member(targets, targetName) &&
            mappingp(targets[targetName]))
        {
            ret[targetName] = ([
                "object": targets[targetName]["object"],
                "quantity": quantity
            ]);
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string createLocalMarketQuoteId(int quantity)
{
    string ret = 0;
    if (Port->hasLocalMarket() &&
        Port->supportsLocalMarketItem(itemPath))
    {
        mapping quote = getService("trading")->quoteLocalMarketOrder(
            Port, itemPath, quantity, action);
        if (mappingp(quote) && member(quote, "id") &&
            stringp(quote["id"]))
        {
            ret = quote["id"];
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask void InitializeSelector()
{
    AllowUndo = 1;
    AllowAbort = 1;
    HasDescription = 0;
    SuppressColon = 1;
    Type = "Select Quantity";
    Data = ([]);
    transactionWasSuccessful = 0;
    confirming = 0;
    pendingTotal = 0;
    pendingQuoteId = 0;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask void setUpUserForSelection()
{
    object itemObj = load_object(itemPath);
    Data = ([]);
    int counter = 1;

    if (confirming)
    {
        Description = sprintf(
            "Review %d units of %s to %s for %d gold.\n",
            totalAllocatedQuantity(),
            itemObj ? itemObj->query("name") : itemPath,
            action, pendingTotal);
        if (mappingp(pendingMarketQuote))
        {
            Description += sprintf("Executable: %d units; first unit: %d "
                "gold; last unit: %d gold; average: %.2f gold.\n",
                pendingMarketQuote["executable quantity"],
                pendingMarketQuote["first unit price"],
                pendingMarketQuote["last unit price"],
                pendingMarketQuote["average unit price"]);
            if (pendingMarketQuote["spread basis points"] > 0)
            {
                Description += sprintf("Market adjustment: %s%.2f%%.\n",
                    pendingMarketQuote["action"] == "buy" ? "+" : "-",
                    to_float(pendingMarketQuote["spread basis points"]) /
                        100.0);
            }
        }
        Data[to_string(counter++)] = ([
            "name": "Confirm order",
            "type": "confirm",
            "description": "Commit this quoted order.",
            "canShow": 1
        ]);
        Data[to_string(counter)] = ([
            "name": "Back",
            "type": "back",
            "description": "Return to target allocation.",
            "canShow": 1
        ]);
    }
    else
    {
        if (singleSource && sizeof(targetOrder) == 1 && !awaitingQuantity)
        {
            currentTarget = targetOrder[0];
            awaitingQuantity = 1;
            selectingTarget = 0;
        }

        if (awaitingQuantity && currentTarget)
        {
            int maxQty = to_int(targets[currentTarget]["maxQuantity"]);
            string itemName = itemObj ? itemObj->query("name") : itemPath;
            Description = sprintf(
                "How many %s would you like to %s for %s? (1-%d)",
                itemName, action, currentTarget, maxQty);

            int *quantities = ({ 1, 5, 10, 25, 50, 100, maxQty });
            quantities = sort_array(m_indices(mkmapping(quantities)),
                (: $1 > $2 :));
            foreach (int qty in quantities)
            {
                if (qty <= maxQty && qty >= 1)
                {
                    int totalCost = qty * pricePerUnit;
                    int available = 1;
                    if (Port->hasLocalMarket() &&
                        Port->supportsLocalMarketItem(itemPath))
                    {
                        mapping preview = getService("trading")->
                            previewLocalMarketOrder(Port, itemPath, qty,
                                action);
                        available = mappingp(preview) &&
                            member(preview, "valid") && preview["valid"];
                        if (available)
                        {
                            totalCost = preview["total"];
                            if (action == "buy" &&
                                getService("trading")->getTradingCash(User) <
                                    totalCost)
                            {
                                available = 0;
                            }
                        }
                    }
                    if (available)
                    {
                        Data[to_string(counter++)] = ([
                            "name": (qty == maxQty) ?
                                sprintf("All units (%d gold)", totalCost) :
                                sprintf("%d unit%s (%d gold)", qty,
                                    (qty == 1) ? "" : "s", totalCost),
                            "type": "quantity",
                            "quantity": qty,
                            "quote id": 0,
                            "description": sprintf(
                                "Select %d units for %s.", qty,
                                currentTarget),
                            "canShow": 1
                        ]);
                    }
                }
            }

            if (!Port->hasLocalMarket() ||
                !Port->supportsLocalMarketItem(itemPath))
            {
                Data[to_string(counter++)] = ([
                    "name": "Custom Quantity",
                    "type": "custom",
                    "description": "Enter a specific quantity.",
                    "canShow": 1
                ]);
            }
            Data[to_string(counter++)] = ([
                "name": "Cancel",
                "type": "exit",
                "description": "Cancel this transaction.",
                "canShow": 1
            ]);
        }
        else if (selectingTarget &&
            (!singleSource || sizeof(targetOrder) > 1))
        {
            Description = sprintf(
                "Select which vehicle/warehouse to %s units %s.",
                action, (action == "buy" ? "for" : "from"));
            foreach (string name in targetOrder)
            {
                int allocated = member(allocations, name) ?
                    allocations[name] : 0;
                Data[to_string(counter++)] = ([
                    "name": allocated ?
                        sprintf("%s (%d allocated)", name, allocated) : name,
                    "target": name,
                    "type": "target",
                    "description": sprintf(
                        "Allocate units for %s (max %d).", name,
                        targets[name]["maxQuantity"]),
                    "canShow": 1
                ]);
            }
            if (!singleSource && sizeof(allocations))
            {
                int totalQuantity = totalAllocatedQuantity();
                int totalCost = totalQuantity * pricePerUnit;
                if (Port->hasLocalMarket() &&
                    Port->supportsLocalMarketItem(itemPath))
                {
                    mapping preview = getService("trading")->
                        previewLocalMarketOrder(Port, itemPath,
                            totalQuantity, action);
                    if (mappingp(preview) && member(preview, "total"))
                    {
                        totalCost = preview["total"];
                    }
                }
                Data[to_string(counter++)] = ([
                    "name": sprintf("Review order (%d units, %d gold)",
                        totalQuantity, totalCost),
                    "type": "review",
                    "description":
                        "Review all target allocations before commit.",
                    "canShow": 1
                ]);
            }
            Data[to_string(counter++)] = ([
                "name": "Cancel",
                "type": "exit",
                "description": "Cancel this transaction.",
                "canShow": 1
            ]);
        }
        else
        {
            Description =
                "No available vehicles or warehouse space for this transaction.";
            Data["1"] = ([
                "name": "Cancel",
                "type": "exit",
                "description": "Cancel this transaction.",
                "canShow": 1
            ]);
        }
    }

    getService("log")->log("quantitySelectorLog", sprintf("QuantitySelector Data: %O", Data));
}

/////////////////////////////////////////////////////////////////////////////
private nomask void beginOrderReview()
{
    string failure = 0;
    int quantity = totalAllocatedQuantity();

    pendingQuoteId = 0;
    pendingMarketQuote = 0;
    pendingTotal = quantity * pricePerUnit;
    if (quantity <= 0)
    {
        failure = "Select at least one unit before reviewing the order.";
    }
    else if (Port->hasLocalMarket() &&
        Port->supportsLocalMarketItem(itemPath))
    {
        object tradingService = getService("trading");
        mapping preview = tradingService->previewLocalMarketOrder(
            Port, itemPath, quantity, action);
        if (!mappingp(preview) || !preview["valid"])
        {
            failure = localMarketQuoteFailure(quantity);
        }
        else
        {
            mapping quote = tradingService->quoteLocalMarketOrder(
                Port, itemPath, quantity, action);
            if (!mappingp(quote) || !member(quote, "id") ||
                !stringp(quote["id"]) || !member(quote, "total"))
            {
                failure = "The market quote expired; review the order again.";
            }
            else
            {
                pendingQuoteId = quote["id"];
                pendingTotal = quote["total"];
                pendingMarketQuote = quote + ([]);
            }
        }
    }

    if (!stringp(failure) && action == "buy" &&
        getService("trading")->getTradingCash(User) < pendingTotal)
    {
        failure = "You no longer have enough gold for this order.";
    }

    if (stringp(failure))
    {
        tell_object(User, configuration->decorate(failure, "failure",
            "selector", User->colorConfiguration()));
    }
    else
    {
        confirming = 1;
    }
    setUpUserForSelection();
    tell_object(User, displayMessage());
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int processSelection(string selection)
{
    int ret = -1;

    if (User)
    {
        // Handle custom quantity input first, regardless of menu options
        if (awaitingCustomQuantity)
        {
            awaitingCustomQuantity = 0;
            int qty = to_int(selection);
            int maxQty = 0;
            if (currentTarget && member(targets, currentTarget))
            {
                maxQty = targets[currentTarget]["maxQuantity"];
            }
            if (qty >= 1 && qty <= maxQty)
            {
                allocations[currentTarget] = qty;
                awaitingQuantity = 0;
                string prevTarget = currentTarget;
                currentTarget = 0;
                if (singleSource)
                {
                    mapping allocationMap = ([]);
                    allocationMap[prevTarget] = ([
                        "object": targets[prevTarget]["object"],
                        "quantity": qty
                    ]);
                    transactionWasSuccessful =
                        executeTransaction(allocationMap,
                            createLocalMarketQuoteId(qty));
                    notifySynchronous("onSelectorCompleted");
                    ret = 1;
                }
                else
                {
                    selectingTarget = 1;
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                }
            }
            else
            {
                tell_object(User, configuration->decorate(
                    sprintf("Invalid quantity. Must be between 1 and %d.", maxQty),
                    "failure", "selector", User->colorConfiguration()));
                tell_object(User, displayMessage());
            }
        }
        else if (confirming)
        {
            if (member(Data, selection))
            {
                if (Data[selection]["type"] == "confirm")
                {
                    transactionWasSuccessful = executeTransaction(
                        buildAllocationMap(), pendingQuoteId);
                    pendingQuoteId = 0;
                    confirming = 0;
                    notifySynchronous("onSelectorCompleted");
                    ret = 1;
                }
                else if (Data[selection]["type"] == "back")
                {
                    pendingQuoteId = 0;
                    confirming = 0;
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                }
            }
        }
        else if (awaitingQuantity && currentTarget)
        {
            int maxQty = targets[currentTarget]["maxQuantity"];
            if (member(Data, selection))
            {
                if (Data[selection]["type"] == "exit")
                {
                    ret = 1;
                }
                else if (Data[selection]["type"] == "quantity")
                {
                    int qty = Data[selection]["quantity"];
                    allocations[currentTarget] = qty;
                    awaitingQuantity = 0;
                    string prevTarget = currentTarget;
                    currentTarget = 0;

                    // Immediately execute transaction for single source
                    if (singleSource)
                    {
                        mapping allocationMap = ([]);
                        allocationMap[prevTarget] = ([
                            "object": targets[prevTarget]["object"],
                            "quantity": qty
                        ]);
                        transactionWasSuccessful =
                            executeTransaction(allocationMap,
                                createLocalMarketQuoteId(qty));
                        notifySynchronous("onSelectorCompleted");
                        ret = 1;
                    }
                    else
                    {
                        selectingTarget = 1;
                        setUpUserForSelection();
                        tell_object(User, displayMessage());
                        ret = -1;
                    }
                }
                else if (Data[selection]["type"] == "custom")
                {
                    tell_object(User, configuration->decorate(
                        sprintf("Enter quantity for %s (1-%d): ", currentTarget, maxQty),
                        "instructions", "selector", User->colorConfiguration()));
                    awaitingCustomQuantity = 1;
                    ret = -1;
                }
            }
        }
        else if (selectingTarget &&
            (!singleSource || sizeof(targetOrder) > 1))
        {
            if (member(Data, selection))
            {
                if (Data[selection]["type"] == "exit")
                {
                    ret = 1;
                }
                else if (Data[selection]["type"] == "review")
                {
                    beginOrderReview();
                }
                else if (Data[selection]["type"] == "target")
                {
                    currentTarget = Data[selection]["target"];
                    awaitingQuantity = 1;
                    selectingTarget = 0;
                    setUpUserForSelection();
                    tell_object(User, displayMessage());
                    ret = -1;
                }
            }
        }
        else
        {
            tell_object(User, displayMessage());
        }
    }

    return ret;
}

/////////////////////////////////////////////////////////////////////////////
protected nomask int suppressMenuDisplay()
{
    return awaitingCustomQuantity;
}

/////////////////////////////////////////////////////////////////////////////
protected int handleSpecialSelection()
{
    return awaitingCustomQuantity;
}

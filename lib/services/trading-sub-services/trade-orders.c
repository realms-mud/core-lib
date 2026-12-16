//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private int executeAtomicLegacyOrder(object user, object port, string item,
    mapping allocationMap, int pricePerUnit, string action)
{
    int ret = 0;
    string failure = 0;
    int quantity = 0;

    if (!objectp(user) || !objectp(port) ||
        !function_exists("isPort", port) || !port->isPort() ||
        !stringp(item) || !sizeof(item) || !mappingp(allocationMap) ||
        !sizeof(allocationMap))
    {
        failure = action == "buy" ?
            "The purchase request is no longer valid." :
            "The sale request is no longer valid.";
    }
    else if (!function_exists("hasLocalMarket", port) ||
        !port->hasLocalMarket() ||
        !function_exists("supportsLocalMarketItem", port) ||
        !port->supportsLocalMarketItem(item))
    {
        failure = "This market order cannot be settled atomically.";
    }
    else if (!function_exists("getItemPrice", port) ||
        port->getItemPrice(item) != pricePerUnit)
    {
        failure = "The quoted price changed. Review the refreshed offer "
            "before retrying.";
    }

    if (!stringp(failure))
    {
        foreach (string targetName in m_indices(allocationMap))
        {
            mixed entry = allocationMap[targetName];
            if (!mappingp(entry) || !intp(entry["quantity"]) ||
                entry["quantity"] <= 0)
            {
                failure = sprintf("The allocation for '%s' is no longer "
                    "valid.", targetName);
            }
            else
            {
                quantity += entry["quantity"];
            }
        }
        if (!stringp(failure) && quantity <= 0)
        {
            failure = "The market order quantity is invalid.";
        }
    }

    if (!stringp(failure))
    {
        mapping quote = this_object()->quoteLocalMarketOrder(port, item,
            quantity, action);
        if (!mappingp(quote) || !stringp(quote["id"]) ||
            !sizeof(quote["id"]))
        {
            failure = "The market cannot quote this order.";
        }
        else
        {
            ret = this_object()->processLocalMarketOrder(user, port,
                quote["id"], allocationMap);
        }
    }

    if (!ret && stringp(failure) && objectp(user))
    {
        object config = getService("configuration");
        tell_object(user, config->decorate(failure, "failure", "selector",
            user->colorConfiguration()));
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public nomask int processBuy(object user, object port, string item,
    mapping allocationMap, int pricePerUnit)
{
    return executeAtomicLegacyOrder(user, port, item, allocationMap,
        pricePerUnit, "buy");
}

/////////////////////////////////////////////////////////////////////////////
public nomask int processSell(object user, object port, string item,
    mapping allocationMap, int pricePerUnit)
{
    return executeAtomicLegacyOrder(user, port, item, allocationMap,
        pricePerUnit, "sell");
}

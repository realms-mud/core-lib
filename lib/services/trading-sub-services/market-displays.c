//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

/////////////////////////////////////////////////////////////////////////////
private nomask string localMarketCondition(mapping market)
{
    string ret = "normal";
    int stock = market["stock"];
    int target = market["target"];

    if (stock * 3 <= target)
    {
        ret = "shortage";
    }
    else if (stock * 3 >= target * 2)
    {
        ret = "surplus";
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string localMarketAdjustment(mapping market)
{
    string ret = "0%";
    int adjustment = to_int((market["local factor"] - 1.0) * 100);
    if (adjustment > 0)
    {
        ret = sprintf("+%d%%", adjustment);
    }
    else if (adjustment < 0)
    {
        ret = sprintf("-%d%%", -adjustment);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string localMarketQuotePrice(mapping quote)
{
    string ret = "unavailable";
    if (mappingp(quote) && quote["valid"] &&
        intp(quote["first unit price"]) && quote["first unit price"] > 0)
    {
        ret = sprintf("%d gold", quote["first unit price"]);
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private nomask string marketPriceLine(object port, string item,
    object configurationService, string colorConfiguration)
{
    string ret = "";
    if (function_exists("hasLocalMarket", port) && port->hasLocalMarket())
    {
        if (function_exists("supportsLocalMarketItem", port) &&
            port->supportsLocalMarketItem(item) &&
            function_exists("previewLocalMarketOrder", port) &&
            function_exists("getLocalMarketConfiguration", port))
        {
            mapping market = port->getLocalMarketConfiguration(item);
            mapping buyQuote = port->previewLocalMarketOrder(item, 1, "buy");
            mapping sellQuote = port->previewLocalMarketOrder(item, 1,
                "sell");
            ret = sprintf("you pay %s | merchant pays %s | stock %d/%d "
                "(%s) | local %s from base",
                localMarketQuotePrice(buyQuote),
                localMarketQuotePrice(sellQuote), market["stock"],
                market["target"], localMarketCondition(market),
                localMarketAdjustment(market));
        }
        else
        {
            ret = "not traded at this market";
        }
    }
    else
    {
        int price = port->getItemPrice(item);
        ret = price > 0 ?
            sprintf("indicative price %d gold; local tradeability is "
                "not configured", price) :
            "not traded at this port";
    }

    return configurationService->decorate(ret, "selector field data",
        "selector", colorConfiguration);
}

/////////////////////////////////////////////////////////////////////////////
public string getTradingHelpDisplay(object player)
{
    string colorConfiguration = player->colorConfiguration();
    string charset = player->charsetConfiguration();
    object commandsService = getService("commands");
    object configurationService = getService("configuration");
    string ret = commandsService->buildBanner(colorConfiguration, charset,
        "top", "Trading Commands");

    ret += commandsService->banneredContent(colorConfiguration, charset,
        configurationService->decorate("trade",
            "selector menu name", "selector", colorConfiguration) +
        configurationService->decorate(
            " - Enter the trading subsystem", "selector description",
            "selector", colorConfiguration));
    ret += commandsService->banneredContent(colorConfiguration, charset,
        configurationService->decorate("prices",
            "selector menu name", "selector", colorConfiguration) +
        configurationService->decorate(
            " - View current market prices", "selector description",
            "selector", colorConfiguration));
    ret += commandsService->banneredContent(colorConfiguration, charset,
        configurationService->decorate("contracts",
            "selector menu name", "selector", colorConfiguration) +
        configurationService->decorate(
            " - View available trading contracts", "selector description",
            "selector", colorConfiguration));
    ret += commandsService->banneredContent(colorConfiguration, charset,
        configurationService->decorate("travel",
            "selector menu name", "selector", colorConfiguration) +
        configurationService->decorate(
            " - View/initiate travel to other ports", "selector description",
            "selector", colorConfiguration));
    ret += commandsService->banneredContent(colorConfiguration, charset,
        configurationService->decorate("warehouse",
            "selector menu name", "selector", colorConfiguration) +
        configurationService->decorate(
            " - Manage your warehouse inventory", "selector description",
            "selector", colorConfiguration));
    ret += commandsService->buildBanner(colorConfiguration, charset,
        "bottom", "-");
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public string getMarketPricesDisplay(object player, object port)
{
    string colorConfiguration = player->colorConfiguration();
    string charset = player->charsetConfiguration();
    object tradingService = getService("trading");
    object commandsService = getService("commands");
    object configurationService = getService("configuration");
    string ret = commandsService->buildBanner(colorConfiguration, charset,
        "top", sprintf("%s Market Prices", port->getPortName()));

    if (function_exists("hasLocalMarket", port) && port->hasLocalMarket())
    {
        ret += commandsService->banneredContent(colorConfiguration, charset,
            configurationService->decorate(sprintf(
                "One-unit executable quotes generated at %s.",
                ctime(time())), "selector instructions", "selector",
                colorConfiguration));
    }

    foreach (string item in tradingService->getAllTradingItems())
    {
        object itemObject = load_object(item);
        if (objectp(itemObject))
        {
            string itemLine = configurationService->decorate(
                sprintf("%-25s: ", itemObject->query("name")),
                "selector field header", "selector", colorConfiguration) +
                marketPriceLine(port, item, configurationService,
                    colorConfiguration);
            ret += commandsService->banneredContent(colorConfiguration,
                charset, itemLine);
        }
    }

    ret += commandsService->banneredContent(colorConfiguration, charset,
        configurationService->decorate(
            "Use 'trade' to enter the trading subsystem.",
            "selector instructions", "selector", colorConfiguration));
    ret += commandsService->buildBanner(colorConfiguration, charset,
        "bottom", "-");
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
public mapping getAvailableGoods(object port, object trader)
{
    mapping goods = ([]);
    object tradingService = getService("trading");
    if (objectp(port) && port->isPort())
    {
        int counter = 1;
        foreach (string item in tradingService->getAllTradingItems())
        {
            int localMarket = function_exists("hasLocalMarket", port) &&
                port->hasLocalMarket();
            int supported = !localMarket ||
                (function_exists("supportsLocalMarketItem", port) &&
                    port->supportsLocalMarketItem(item));
            if (supported)
            {
                object itemObject;
                string err = catch (itemObject = load_object(item); nolog);
                if (!err && objectp(itemObject))
                {
                    int price = 0;
                    if (localMarket)
                    {
                        if (function_exists("previewLocalMarketOrder", port))
                        {
                            mapping quote = port->previewLocalMarketOrder(
                                item, 1, "buy");
                            if (mappingp(quote) && quote["valid"])
                            {
                                price = quote["first unit price"];
                            }
                        }
                    }
                    else
                    {
                        price = to_int(port->getItemPrice(item));
                    }
                    if (price > 0)
                    {
                        int canAfford =
                            tradingService->getTradingCash(trader) / price;
                        int availableQuantity = canAfford;
                        if (localMarket)
                        {
                            availableQuantity = function_exists(
                                "getLocalMarketStock", port) ?
                                port->getLocalMarketStock(item) : 0;
                        }
                        goods[to_string(counter++)] = ([
                            "name": sprintf("%s (%d gold)",
                                itemObject->query("name"), price),
                            "item path": item,
                            "price": price,
                            "available quantity": availableQuantity,
                            "can afford": canAfford,
                            "canShow": canAfford > 0 &&
                                availableQuantity > 0
                        ]);
                    }
                }
            }
        }
    }
    return goods;
}

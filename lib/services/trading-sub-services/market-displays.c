//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************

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

    foreach (string item in tradingService->getAllTradingItems())
    {
        int price = port->getItemPrice(item);
        object itemObject = load_object(item);
        if (objectp(itemObject))
        {
            string itemLine = configurationService->decorate(
                sprintf("%-25s: ", itemObject->query("name")),
                "selector field header", "selector", colorConfiguration) +
                configurationService->decorate(sprintf("%d gold", price),
                    "selector field data", "selector", colorConfiguration);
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
            int supported = 1;
            if (function_exists("hasLocalMarket", port) &&
                port->hasLocalMarket())
            {
                supported = port->supportsLocalMarketItem(item);
            }
            if (supported)
            {
                object itemObject;
                string err = catch (itemObject = load_object(item); nolog);
                if (!err && objectp(itemObject))
                {
                    int price = to_int(port->getItemPrice(item));
                    if (price > 0)
                    {
                        int canAfford =
                            tradingService->getTradingCash(trader) / price;
                        int availableQuantity = function_exists(
                            "getLocalMarketStock", port) &&
                            port->hasLocalMarket() ?
                            port->getLocalMarketStock(item) : canAfford;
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

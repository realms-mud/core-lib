//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Port;
object MarketPort;
object SecondMarketPort;
object Traveler;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Port = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Port)) destruct(Port);
    if (objectp(MarketPort)) destruct(MarketPort);
    if (objectp(SecondMarketPort)) destruct(SecondMarketPort);
    if (objectp(Traveler)) destruct(Traveler);
}

/////////////////////////////////////////////////////////////////////////////
void EledhelPortCanBeReachedAndExitedThroughTheAuthoredMarket()
{
    object street = load_object(
        "/areas/eledhel/southern-city/19x5.c");
    object marketShop = load_object(
        "/areas/eledhel/southern-city/market/0x0.c");
    object marketRoom = load_object(
        "/areas/eledhel/southern-city/market/1x0.c");
    object portRoom = load_object(
        "/lib/modules/domains/trading/ports/eledhel.c");
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    ExpectTrue(portRoom->supportsLocalMarketItem(oakPath));
    ExpectTrue(member(portRoom->getScheduledLocalMarketItems(), oakPath) >
        -1);
    mapping marketQuote =
        portRoom->previewLocalMarketOrder(oakPath, 1, "buy");
    ExpectEq(250, marketQuote["spread basis points"]);
    Traveler = clone_object("/lib/tests/support/services/mockPlayer.c");
    Traveler->Name("eledhelportvisitor");
    Traveler->addCommands();
    move_object(Traveler, street);

    command("east", Traveler);
    ExpectEq(marketShop, environment(Traveler),
        "The street's existing market entrance is walkable");
    command("east", Traveler);
    ExpectEq(marketRoom, environment(Traveler),
        "The market connects to its existing storeroom");
    command("east", Traveler);
    ExpectEq(portRoom, environment(Traveler),
        "The authored market passage reaches Eledhel's trade district");
    Traveler->resetCatchList();
    command("prices", Traveler);
    ExpectSubStringMatch("Eledhel Market Prices",
        Traveler->caughtMessage(),
        "The authored Eledhel port board exposes local prices");
    command("west", Traveler);
    ExpectEq(marketRoom, environment(Traveler),
        "The trade district returns visitors to the authored market");
    command("west", Traveler);
    ExpectEq(marketShop, environment(Traveler));
    command("west", Traveler);
    ExpectEq(street, environment(Traveler),
        "Visitors can leave the market and return to the city street");
}

/////////////////////////////////////////////////////////////////////////////
void EthylTirathPortCanBeReachedAndExitedThroughItsAuthoredOffice()
{
    object cityEntrance = load_object("/areas/ethyl-tirath/city/12x9.c");
    object dock = load_object("/areas/ethyl-tirath/city/18x5.c");
    object portOffice = load_object(
        "/areas/ethyl-tirath/city/port-office/0x0.c");
    object portOfficeExtension = load_object(
        "/areas/ethyl-tirath/city/port-office/0x1.c");
    object port = load_object(
        "/lib/modules/domains/trading/ports/ethyl-tirath.c");
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    ExpectTrue(port->supportsLocalMarketItem(oakPath));
    ExpectTrue(member(port->getScheduledLocalMarketItems(), oakPath) > -1);
    Traveler = clone_object("/lib/tests/support/services/mockPlayer.c");
    Traveler->Name("ethylportvisitor");
    Traveler->addCommands();
    move_object(Traveler, cityEntrance);

    for (int step = 0; step < 4; step++)
    {
        command("north", Traveler);
    }
    ExpectEq(load_object("/areas/ethyl-tirath/city/12x5.c"),
        environment(Traveler),
        "The city entrance connects to the authored port road");
    for (int step = 0; step < 6; step++)
    {
        command("east", Traveler);
    }
    ExpectEq(dock, environment(Traveler),
        "The authored road reaches the city dock");
    command("south", Traveler);
    ExpectEq(portOffice, environment(Traveler),
        "The authored dock connects to the port office");
    command("east", Traveler);
    ExpectEq(portOfficeExtension, environment(Traveler));
    command("east", Traveler);
    ExpectEq(port, environment(Traveler),
        "The port office connects to the trading port");
    Traveler->resetCatchList();
    command("prices", Traveler);
    ExpectSubStringMatch("Ethyl-Tirath Market Prices",
        Traveler->caughtMessage(),
        "The authored port board exposes local trading information");
    command("west", Traveler);
    ExpectEq(portOfficeExtension, environment(Traveler),
        "Visitors can return from the port");
    command("west", Traveler);
    ExpectEq(portOffice, environment(Traveler));
    command("north", Traveler);
    ExpectEq(dock, environment(Traveler),
        "Visitors can return to the authored city dock");
    for (int step = 0; step < 6; step++)
    {
        command("west", Traveler);
    }
    for (int step = 0; step < 4; step++)
    {
        command("south", Traveler);
    }
    ExpectEq(cityEntrance, environment(Traveler),
        "Visitors can walk back to the city entrance");
}

/////////////////////////////////////////////////////////////////////////////
void AuthoredPortsQuoteScheduledWoodAndMetalCommodities()
{
    string *commodities = ({
        "/lib/instances/items/materials/wood/oak.c",
        "/lib/instances/items/materials/metal-ores/iron.c",
        "/lib/instances/items/materials/metal-ores/copper.c",
        "/lib/instances/items/materials/metal-ores/tin.c",
        "/lib/instances/items/materials/stone/coal.c"
    });
    object *ports = ({
        load_object("/lib/modules/domains/trading/ports/eledhel.c"),
        load_object("/lib/modules/domains/trading/ports/ethyl-tirath.c")
    });

    foreach (object port in ports)
    {
        foreach (string item in commodities)
        {
            ExpectTrue(port->supportsLocalMarketItem(item),
                sprintf("%s should quote %s", port->getPortName(), item));
            ExpectTrue(member(port->getScheduledLocalMarketItems(), item) >=
                0, sprintf("%s should schedule %s",
                    port->getPortName(), item));
            mapping quote = port->previewLocalMarketOrder(item, 1, "buy");
            ExpectTrue(quote["valid"],
                sprintf("%s should have executable stock for %s",
                    port->getPortName(), item));
            ExpectEq(250, quote["spread basis points"]);
            mapping sale = port->previewLocalMarketOrder(item, 1, "sell");
            ExpectTrue(sale["valid"],
                sprintf("%s should have capacity and funds for %s",
                    port->getPortName(), item));
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void TradeRoutesOnlyExposeRegisteredDestinations()
{
    object tradingService = getService("trading");
    object eledhel = tradingService->getPort("Eledhel");
    mapping eledhelRoutes = eledhel->getTradeRoutes();
    object ethylTirath = tradingService->getPort("Ethyl-Tirath");
    mapping ethylTirathRoutes = ethylTirath->getTradeRoutes();
    object hillgarath = tradingService->getPort("Hillgarath");

    ExpectFalse(member(eledhelRoutes, "Hillgarath"));
    ExpectTrue(member(eledhelRoutes, "Ethyl-Tirath"));
    ExpectTrue(member(ethylTirathRoutes, "Eledhel"));
    ExpectFalse(member(eledhelRoutes, "Orothysse"));
    ExpectFalse(member(eledhelRoutes, "Naecis"));
    ExpectEq(0, sizeof(hillgarath->getTradeRoutes()),
        "Ports without a verified world anchor expose no travel routes");

    foreach (object port in tradingService->getAvailablePorts())
    {
        mapping routes = port->getTradeRoutes();
        foreach (string destination in m_indices(routes))
        {
            int registered = 0;
            int anchored = 0;
            foreach (object destinationPort
                in tradingService->getAvailablePorts())
            {
                if (lower_case(destinationPort->getPortName()) ==
                    lower_case(destination))
                {
                    registered = 1;
                    anchored = sizeof(destinationPort->getPortAnchor()) > 0;
                }
            }
            ExpectTrue(registered, sprintf(
                "%s must not expose unregistered destination %s",
                port->getPortName(), destination));
            ExpectTrue(anchored,
                sprintf("%s must expose only anchored destinations",
                    port->getPortName()));
        }
    }
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketPricesUseBothPortFactors()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    object oak = load_object(oakPath);
    int basePrice = oak->query("value") * 100;
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    SecondMarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Adurin Test Market");
    SecondMarketPort->setPortName("Ethyl-Tirath Test Market");
    MarketPort->configureLocalMarketItemWithBudget(oakPath, 0.85, 12, 12,
        1701,
        1000000);
    SecondMarketPort->configureLocalMarketItem(oakPath, 1.20, 8, 10, 2903);

    ExpectEq(to_int(basePrice * 0.85), MarketPort->getItemPrice(oakPath),
        "Adurin wood quote should use its configured local factor");
    ExpectEq(to_int(basePrice * 1.20),
        SecondMarketPort->getItemPrice(oakPath),
        "Ethyl-Tirath wood quote should use its configured local factor");
    ExpectEq(10, SecondMarketPort->getLocalMarketStock(oakPath),
        "Ethyl-Tirath stock should be deterministic from its "
        "configured seed");
    ExpectEq(2, SecondMarketPort->getLocalMarketCapacity(oakPath),
        "The seeded stock should remain below its configured target");
    ExpectTrue(SecondMarketPort->getLocalMarketBudget(oakPath) > 0,
        "Legacy market configuration receives a finite default budget");
    ExpectTrue(MarketPort->supportsLocalMarketItem(oakPath));
    ExpectFalse(MarketPort->supportsLocalMarketItem(
        "/lib/instances/items/materials/metal/iron.c"));
    ExpectEq(0, MarketPort->getItemPrice(
        "/lib/instances/items/materials/metal/iron.c"),
        "Unconfigured goods should not be priced as local-market supply");
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketStockChangesOnlyOnExactOnceSettlement()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Stock Settlement Test Port");
    MarketPort->configureLocalMarketItemWithBudget(oakPath, 0.85, 12, 12,
        1701,
        1000000);
    int initialStock = MarketPort->getLocalMarketStock(oakPath);
    int initialBudget = MarketPort->getLocalMarketBudget(oakPath);
    int basePrice = to_int(load_object(oakPath)->query("value") * 100 *
        0.85);

    mapping firstQuote = MarketPort->quoteLocalMarketOrder(oakPath, 3,
        "buy");
    mapping staleQuote = MarketPort->quoteLocalMarketOrder(oakPath, 2,
        "buy");

    ExpectEq(initialStock, MarketPort->getLocalMarketStock(oakPath),
        "Creating quotes must not reserve or consume stock");
    ExpectEq((basePrice * 245 + 239) / 240 +
        (basePrice * 255 + 239) / 240 +
        (basePrice * 265 + 239) / 240, firstQuote["total"],
        "A multi-unit order should price each unit against shared stock");
    ExpectTrue(MarketPort->settleLocalMarketQuoteForTest(firstQuote["id"]),
        "The first valid quote should settle");
    ExpectEq(initialStock - 3, MarketPort->getLocalMarketStock(oakPath),
        "Settling a buy quote should deplete shared stock");
    ExpectEq(initialBudget + firstQuote["total"],
        MarketPort->getLocalMarketBudget(oakPath),
        "Settling a buy quote should credit the merchant budget");
    ExpectFalse(MarketPort->settleLocalMarketQuoteForTest(firstQuote["id"]),
        "A settled quote cannot be applied a second time");
    ExpectFalse(MarketPort->settleLocalMarketQuoteForTest(staleQuote["id"]),
        "Another quote from the old stock revision must be rejected");

    mapping refill = MarketPort->quoteLocalMarketOrder(oakPath, 3, "sell");
    ExpectTrue(MarketPort->settleLocalMarketQuoteForTest(refill["id"]),
        "Selling supported material should replenish the market");
    ExpectEq(initialStock, MarketPort->getLocalMarketStock(oakPath),
        "Replenishment should restore stock up to its configured target");
    ExpectEq(initialBudget + firstQuote["total"] - refill["total"],
        MarketPort->getLocalMarketBudget(oakPath),
        "Settling a sell quote should debit the merchant budget");

    ExpectEq(0, sizeof(MarketPort->quoteLocalMarketOrder(
        "/lib/instances/items/materials/metal/iron.c", 1, "buy")),
        "Unconfigured goods must not receive local-market quotes");
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketMidpointPricesAreSymmetricAndBulkMatchesSequential()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    int basePrice = load_object(oakPath)->query("value") * 100;
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    SecondMarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Midpoint Buy Test Market");
    SecondMarketPort->setPortName("Midpoint Sell Test Market");
    MarketPort->configureLocalMarketItemWithBudget(oakPath, 1.0, 13, 25, 0,
        1000000);
    SecondMarketPort->configureLocalMarketItemWithBudget(oakPath, 1.0, 12,
        25, 0, 1000000);

    mapping buyQuote = MarketPort->quoteLocalMarketOrder(oakPath, 1, "buy");
    mapping sellQuote = SecondMarketPort->quoteLocalMarketOrder(oakPath, 1,
        "sell");
    int midpointPrice = basePrice * 125 / 100;
    ExpectEq(midpointPrice, buyQuote["total"],
        "A buy uses the midpoint of the stock boundary it crosses");
    ExpectEq(midpointPrice, sellQuote["total"],
        "The reverse sale uses that same stock-boundary midpoint");
    ExpectEq(1, buyQuote["executable quantity"]);
    ExpectEq(midpointPrice, buyQuote["first unit price"]);
    ExpectEq(midpointPrice, buyQuote["last unit price"]);
    ExpectEq(to_float(midpointPrice), buyQuote["average unit price"]);

    destruct(MarketPort);
    destruct(SecondMarketPort);
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    SecondMarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Bulk Midpoint Test Market");
    SecondMarketPort->setPortName("Sequential Midpoint Test Market");
    MarketPort->configureLocalMarketItemWithBudget(oakPath, 1.0, 15, 25, 0,
        1000000);
    SecondMarketPort->configureLocalMarketItemWithBudget(oakPath, 1.0, 15,
        25, 0, 1000000);

    mapping bulkQuote = MarketPort->quoteLocalMarketOrder(oakPath, 4, "buy");
    int sequentialTotal = 0;
    int firstUnitPrice = 0;
    int lastUnitPrice = 0;
    for (int i = 0; i < 4; i++)
    {
        mapping unitQuote = SecondMarketPort->quoteLocalMarketOrder(oakPath,
            1, "buy");
        sequentialTotal += unitQuote["total"];
        if (i == 0)
        {
            firstUnitPrice = unitQuote["total"];
        }
        lastUnitPrice = unitQuote["total"];
        ExpectTrue(SecondMarketPort->settleLocalMarketQuoteForTest(
            unitQuote["id"]),
            "Each sequential unit quote should settle before the next");
    }

    ExpectEq(bulkQuote["total"], sequentialTotal,
        "A bulk quote equals sequential fills across the same stock steps");
    ExpectEq(4, bulkQuote["executable quantity"]);
    ExpectEq(firstUnitPrice, bulkQuote["first unit price"]);
    ExpectEq(lastUnitPrice, bulkQuote["last unit price"]);
    ExpectEq(to_float(bulkQuote["total"]) / 4,
        bulkQuote["average unit price"]);
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketSpreadWidensTheBuySellPriceDifference()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    int basePrice = load_object(oakPath)->query("value") * 100;
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    SecondMarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Spread Buy Test Market");
    SecondMarketPort->setPortName("Spread Sell Test Market");
    MarketPort->configureLocalMarketItemWithSpreadAndBudget(oakPath, 1.0,
        13, 25, 0, 1000000, 500);
    SecondMarketPort->configureLocalMarketItemWithSpreadAndBudget(oakPath,
        1.0, 12, 25, 0, 1000000, 500);

    mapping buyQuote = MarketPort->quoteLocalMarketOrder(oakPath, 1, "buy");
    mapping sellQuote = SecondMarketPort->quoteLocalMarketOrder(oakPath, 1,
        "sell");

    ExpectEq((basePrice * 13125 + 9999) / 10000, buyQuote["total"],
        "Buy quotes apply the configured spread above the midpoint");
    ExpectEq(basePrice * 11875 / 10000, sellQuote["total"],
        "Sell quotes apply the configured spread below the midpoint");
    ExpectTrue(buyQuote["total"] > sellQuote["total"]);
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketRejectsQuoteBeyondMerchantBudget()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Exhausted Budget Test Port");
    MarketPort->configureLocalMarketItemWithBudget(oakPath, 0.85, 0, 12, 0,
        0);

    mapping preview = MarketPort->previewLocalMarketOrder(oakPath, 1,
        "sell");
    ExpectFalse(preview["valid"]);
    ExpectSubStringMatch("The merchant has 0 gold", preview["failure"]);
    ExpectSubStringMatch("no cargo moved", preview["failure"]);
    ExpectEq(0, sizeof(MarketPort->quoteLocalMarketOrder(oakPath, 1,
        "sell")),
        "The port must not quote a sale above its remaining budget");
    ExpectEq(0, MarketPort->getLocalMarketBudget(oakPath));
    ExpectEq(0, MarketPort->getLocalMarketStock(oakPath));
}

/////////////////////////////////////////////////////////////////////////////
void CachedPricesReflectModifierAndGenerationChanges()
{
    string ironBlueprint = "/lib/instances/items/materials/metal/iron.c";
    object iron = load_object(ironBlueprint);
    int basePrice = iron->query("value") * 100;

    int initialPrice = Port->getItemPrice(ironBlueprint);

    Port->adjustMarketPrices("materials", 2.0, 3600);
    int modifiedPrice = Port->getItemPrice(ironBlueprint);

    ExpectEq(to_int(basePrice * 2.0), modifiedPrice,
        "A changed market modifier should refresh a cached quote");

    Port->reset();
    int regeneratedPrice = Port->getItemPrice(ironBlueprint);

    ExpectTrue(regeneratedPrice < modifiedPrice,
        "Generated prices should not retain a quote from the old modifier");
    ExpectTrue(initialPrice > 0, "The initial quote should be available");
}

/////////////////////////////////////////////////////////////////////////////
void ReadingContractBoardDoesNotReplaceOffers()
{
    Port->addContract("fixed_offer", ([
        "item type": "wood",
        "quantity": 10,
        "destination": "Adurin",
        "deadline": ([ "year": 100, "day": 10, "minute": 30 ])
    ]));

    mapping firstRead = Port->getContracts();
    firstRead["fixed_offer"]["quantity"] = 1;
    firstRead["fixed_offer"]["deadline"]["day"] = 1;
    mapping secondRead = Port->getContracts();

    ExpectTrue(member(firstRead, "fixed_offer"));
    ExpectTrue(member(secondRead, "fixed_offer"));
    ExpectEq(10, secondRead["fixed_offer"]["quantity"],
        "A board read cannot change the published offer terms");
    ExpectEq(10, secondRead["fixed_offer"]["deadline"]["day"],
        "Nested offer terms are copied when a board is read");
}

/////////////////////////////////////////////////////////////////////////////
void GeneratedContractsUseSupportedTypesAndConfiguredDestinations()
{
    object tradingService = getService("trading");
    Port->setPortName("First Port");
    Port->setPortAnchor(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    Port->addTradeRoute("maritime", "Ethyl-Tirath", 2);
    Port->reset();

    mapping contracts = Port->getContracts();
    string *supportedTypes = tradingService->getTradingTypes();
    mapping routes = Port->getTradeRoutes();

    ExpectTrue(sizeof(contracts) > 0);
    foreach (string id in m_indices(contracts))
    {
        mapping contract = contracts[id];
        ExpectTrue(member(supportedTypes, contract["item type"]) > -1);
        ExpectTrue(sizeof(tradingService->getItemListForType(
            contract["item type"])) > 0);
        ExpectTrue(member(routes, contract["destination"]));
    }
}

/////////////////////////////////////////////////////////////////////////////
void ContractIdsIncludePortAndGeneration()
{
    object secondPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    Port->setPortName("First Port");
    Port->setPortAnchor(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    Port->addTradeRoute("maritime", "Ethyl-Tirath", 2);
    Port->reset();
    mapping firstGeneration = Port->getContracts();

    ExpectTrue(sizeof(firstGeneration) > 0,
        "A configured port should generate offers");
    string firstId = sizeof(firstGeneration) ?
        m_indices(firstGeneration)[0] : "";
    Port->acceptContract("test-player", firstId);
    Port->reset();
    mapping secondGeneration = Port->getContracts();
    foreach (string id in m_indices(firstGeneration))
    {
        ExpectFalse(member(secondGeneration, id),
            "A new generation must not reuse an old offer identity");
    }

    secondPort->setPortName("First Port");
    secondPort->setPortAnchor(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    secondPort->addTradeRoute("maritime", "Ethyl-Tirath", 2);
    secondPort->reset();
    mapping otherPort = secondPort->getContracts();

    foreach (string id in m_indices(secondGeneration))
    {
        ExpectFalse(member(otherPort, id),
            "Different port objects must not share offer identities");
    }

    destruct(secondPort);
}

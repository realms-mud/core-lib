//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Service;
object MockPort;
object MockTrader;
object MockPlayer;
object MarketPort;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "__inline_lib_tests_services_tradingServiceTest_c_224_#0000"
    });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Service = clone_object("/lib/services/tradingService.c");
    MockPort = clone_object("/lib/tests/support/environment/mockTradePort.c");
    MockPort.setPortName("Mock Trading Port");

    MockTrader = clone_object("/lib/tests/support/services/mockPlayer.c");
    MockPlayer = clone_object("/lib/tests/support/services/mockPlayer.c");
    MockTrader->Name("other-trader");
    MockTrader->initializeTrader();
    MockPlayer->Name("test-trader");
    MockPlayer->initializeTrader();
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Service)) destruct(Service);
    if (objectp(MockPort)) destruct(MockPort);
    if (objectp(MockTrader)) destruct(MockTrader);
    if (objectp(MockPlayer)) destruct(MockPlayer);
    if (objectp(MarketPort)) destruct(MarketPort);
}

/////////////////////////////////////////////////////////////////////////////
void RegisterPortAndGetPort()
{
    int initialPorts = sizeof(Service.getAvailablePorts());

    Service.registerPort(MockPort);
    object *ports = Service.getAvailablePorts();

    ExpectTrue(sizeof(ports) == initialPorts + 1, "Port registered successfully");
    ExpectTrue(member(ports, MockPort) >= 0,
        "Registered port is returned by getAvailablePorts");

    object port = Service.getPort(MockPort.getPortName());
    ExpectEq(MockPort, port, "getPort returns the registered port");
}

/////////////////////////////////////////////////////////////////////////////
void RegisterPortRejectsInvalidPort()
{
    object notAPort = clone_object("/lib/tests/support/environment/mockTradeEnvironment.c");
    string error = catch(Service.registerPort(notAPort); nolog);
    ExpectTrue(stringp(error) && sizeof(error), "registerPort raises error for invalid port");
    destruct(notAPort);
}

/////////////////////////////////////////////////////////////////////////////
void GetPortRaisesErrorForUnknownPort()
{
    string error = catch(Service.getPort("Nonexistent Port"); nolog);
    ExpectTrue(stringp(error) && sizeof(error), "getPort raises error for unknown port");
}

/////////////////////////////////////////////////////////////////////////////
void GetAvailablePortsRemovesInvalidObjects()
{
    Service.registerPort(MockPort);

    object *ports = Service.getAvailablePorts();
    int numberOfPorts = sizeof(ports);
    ExpectTrue(numberOfPorts > 1, "getAvailablePorts returns valid ports");

    // Simulate port being destructed
    destruct(MockPort);
    
    ports = Service.getAvailablePorts();
    ExpectEq(numberOfPorts - 1, sizeof(ports), 
        "getAvailablePorts removes destructed ports");
}

/////////////////////////////////////////////////////////////////////////////
void GetTradingTypesReturnsAllTypes()
{
    string *types = Service.getTradingTypes();
    ExpectTrue(pointerp(types) && sizeof(types), "getTradingTypes returns a non-empty array");
    // Spot check for some expected types
    ExpectTrue(member(types, "metal") > -1, "metal is a trading type");
    ExpectTrue(member(types, "food") > -1, "food is a trading type");
    ExpectTrue(member(types, "spices") > -1, "spices is a trading type");
}

/////////////////////////////////////////////////////////////////////////////
void GetItemListForTypeReturnsItems()
{
    string *types = Service.getTradingTypes();
    foreach(string type in types)
    {
        string *items = Service.getItemListForType(type);
        ExpectTrue(pointerp(items), sprintf("getItemListForType returns an array for type %s", type));
        // It's possible for some types to be empty if directories are empty, so just check for array
    }
}

/////////////////////////////////////////////////////////////////////////////
void GetAllTradingItemsReturnsFlatList()
{
    string *allItems = Service.getAllTradingItems();
    ExpectTrue(pointerp(allItems), "getAllTradingItems returns an array");
    // Should contain at least some items if directories/files exist
}

/////////////////////////////////////////////////////////////////////////////
void GetTradingHelpDisplayReturnsString()
{
    MockPlayer.Name("testtrader");
    string display = Service.getTradingHelpDisplay(MockPlayer);
    ExpectTrue(stringp(display), "getTradingHelpDisplay returns a string");
    ExpectTrue(sizeof(regexp(({ display }), ".*Trading Commands.*")), "Display contains Trading Commands");
}

/////////////////////////////////////////////////////////////////////////////
void GetAvailableGoodsReturnsMapping()
{
    Service.registerPort(MockPort);
    mapping goods = Service.getAvailableGoods(MockPort, MockTrader);
    ExpectTrue(mappingp(goods), "getAvailableGoods returns a mapping");
}

/////////////////////////////////////////////////////////////////////////////
void GetAvailableGoodsOmitsItemsWithNonpositivePrices()
{
    Service.registerPort(MockPort);
    string *items = Service.getAllTradingItems();

    if (sizeof(items) > 1)
    {
        MockPort.setTestItemPrice(items[0], 0);
        MockPort.setTestItemPrice(items[1], -10);

        mapping goods = Service.getAvailableGoods(MockPort, MockTrader);
        int includesInvalidPrice = 0;
        foreach (string key in m_indices(goods))
        {
            if ((goods[key]["item path"] == items[0]) ||
                (goods[key]["item path"] == items[1]))
            {
                includesInvalidPrice = 1;
            }
        }

        ExpectFalse(includesInvalidPrice,
            "Items with zero or negative prices are not offered");
    }
}

/////////////////////////////////////////////////////////////////////////////
void GetCargoForSaleReturnsMapping()
{
    Service.registerPort(MockPort);
    mapping cargo = Service.getCargoForSale(MockTrader, MockPort);
    ExpectTrue(mappingp(cargo), "getCargoForSale returns a mapping");
}

/////////////////////////////////////////////////////////////////////////////
void CalculateWarehouseUsedReturnsSum()
{
    mapping warehouse = ([ "inventory": ([ "/lib/instances/items/food/bread/wheat-bread": 5, "/lib/instances/items/materials/metal/iron": 3 ]) ]);
    int used = Service.calculateWarehouseUsed(warehouse);
    ExpectEq(8, used, "calculateWarehouseUsed returns correct sum");
}

/////////////////////////////////////////////////////////////////////////////
void FormatTradingMessageReturnsDecoratedString()
{
    MockPlayer.Name("testtrader");
    string msg = Service.formatTradingMessage("Success!", "success", MockPlayer);
    ExpectTrue(stringp(msg), "formatTradingMessage returns a string");
    msg = Service.formatTradingMessage("Failure!", "failure", MockPlayer);
    ExpectTrue(stringp(msg), "formatTradingMessage returns a string");
    msg = Service.formatTradingMessage("Warning!", "warning", MockPlayer);
    ExpectTrue(stringp(msg), "formatTradingMessage returns a string");
    msg = Service.formatTradingMessage("Info!", "info", MockPlayer);
    ExpectTrue(stringp(msg), "formatTradingMessage returns a string");
}

/////////////////////////////////////////////////////////////////////////////
void IsValidTradeItemReturnsCorrectly()
{
    string *allItems = Service.getAllTradingItems();
    if (sizeof(allItems))
    {
        ExpectTrue(Service.isValidTradeItem(allItems[0]), "isValidTradeItem returns true for valid item");
    }
    int result = Service.isValidTradeItem("/lib/instances/items/food/imaginary-item");
    ExpectFalse(result, "isValidTradeItem returns false for invalid item");
}


/////////////////////////////////////////////////////////////////////////////
void GetTradeRouteTypesReturnsMapping()
{
    mapping routes = Service.getTradeRouteTypes();
    ExpectTrue(mappingp(routes), "getTradeRouteTypes returns a mapping");
    ExpectTrue(member(routes, "maritime") > -1, "maritime route exists");
    ExpectTrue(member(routes, "overland") > -1, "overland route exists");
    ExpectTrue(member(routes, "river") > -1, "river route exists");
}

/////////////////////////////////////////////////////////////////////////////
void ValidSingleItemReturnsTrue()
{
    string *allItems = Service->getAllTradingItems();
    string validItem = sizeof(allItems) ? allItems[0] : "/lib/instances/items/materials/metal/iron.c";
    ExpectTrue(Service->isValidTradingItem(validItem), "A valid single item string should return true");
}

/////////////////////////////////////////////////////////////////////////////
void InvalidSingleItemReturnsFalse()
{
    string invalidItem = "/lib/instances/items/materials/metal/not-a-real-item.c";
    ExpectFalse(Service->isValidTradingItem(invalidItem), "An invalid single item string should return false");
}

/////////////////////////////////////////////////////////////////////////////
void ArrayOfThreeValidItemsReturnsTrue()
{
    string *allItems = Service->getAllTradingItems();
    string *validItems = allItems[0..2];
    ExpectTrue(Service->isValidTradingItem(validItems), "An array of three valid items should return true");
}

/////////////////////////////////////////////////////////////////////////////
void ArrayWithInvalidItemReturnsFalse()
{
    string *allItems = Service->getAllTradingItems();
    string *items = ({ allItems[0], allItems[1], "/lib/instances/items/materials/metal/not-a-real-item.c" });
    ExpectFalse(Service->isValidTradingItem(items), "An array with an invalid item should return false");
}

/////////////////////////////////////////////////////////////////////////////
void ArrayOfObjectsReturnsTrueIfAllValid()
{
    string *allItems = Service->getAllTradingItems();
    object *objects = map(allItems[0..2], (: load_object($1) :));
    ExpectTrue(Service->isValidTradingItem(objects), "An array of valid item objects should return true");
}

/////////////////////////////////////////////////////////////////////////////
void ArrayOfObjectsReturnsFalseIfAnyInvalid()
{
    string *allItems = Service->getAllTradingItems();
    object *objects = ({ load_object(allItems[0]), load_object(allItems[1]), clone_object("/lib/core/thing.c") });
    ExpectFalse(Service->isValidTradingItem(objects), "An array with an invalid object should return false");
}

/////////////////////////////////////////////////////////////////////////////
void BuyRejectsChangedQuoteWithoutChangingBalancesOrCargo()
{
    string item = "/lib/instances/items/materials/metal/iron.c";
    MockTrader.initializeTrader();
    MockTrader.addCash(1000);
    object vehicle = MockTrader.addVehicle("wagon", MockPort.getPortName());
    MockPort.setTestItemPrice(item, 200);

    int result = Service.processBuy(MockTrader, MockPort, item,
        ([ "Wagon #1": ([ "object": vehicle, "quantity": 1 ]) ]), 100);

    ExpectFalse(result, "A purchase with a stale quote should be rejected");
    ExpectEq(1000, MockTrader.getCash(),
        "A rejected purchase must not change cash");
    ExpectEq(0, vehicle->getCargoQuantity(item),
        "A rejected purchase must not add cargo");
}

/////////////////////////////////////////////////////////////////////////////
void BuyRejectsRemoteAllocationWithoutPartialPurchase()
{
    string item = "/lib/instances/items/materials/metal/iron.c";
    MockTrader.initializeTrader();
    MockTrader.addCash(1000);
    object localVehicle = MockTrader.addVehicle("wagon",
        MockPort.getPortName());
    object remoteVehicle = MockTrader.addVehicle("wagon", "Other Port");
    MockPort.setTestItemPrice(item, 100);

    int result = Service.processBuy(MockTrader, MockPort, item,
        ([
            "Wagon #1": ([ "object": localVehicle, "quantity": 1 ]),
            "Wagon #2": ([ "object": remoteVehicle, "quantity": 1 ])
        ]), 100);

    ExpectFalse(result, "A remote destination must reject the whole purchase");
    ExpectEq(1000, MockTrader.getCash(),
        "A rejected purchase must not change cash");
    ExpectEq(0, localVehicle->getCargoQuantity(item),
        "A rejected purchase must not partially add local cargo");
}

/////////////////////////////////////////////////////////////////////////////
void SellRejectsRemoteAllocationWithoutPartialSale()
{
    string item = "/lib/instances/items/materials/metal/iron.c";
    MockTrader.initializeTrader();
    object localVehicle = MockTrader.addVehicle("wagon",
        MockPort.getPortName());
    object remoteVehicle = MockTrader.addVehicle("wagon", "Other Port");
    localVehicle->addCargo(item, 1);
    remoteVehicle->addCargo(item, 1);
    MockPort.setTestItemPrice(item, 100);

    int result = Service.processSell(MockTrader, MockPort, item,
        ([
            "Wagon #1": ([ "object": localVehicle, "quantity": 1 ]),
            "Wagon #2": ([ "object": remoteVehicle, "quantity": 1 ])
        ]), 100);

    ExpectFalse(result, "A remote source must reject the whole sale");
    ExpectEq(0, MockTrader.getCash(),
        "A rejected sale must not change cash");
    ExpectEq(1, localVehicle->getCargoQuantity(item),
        "A rejected sale must not partially remove local cargo");
    ExpectEq(1, remoteVehicle->getCargoQuantity(item),
        "A rejected sale must preserve remote cargo");
}

/////////////////////////////////////////////////////////////////////////////
void LegacyMarketPurchaseUsesAtomicSettlement()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Legacy Market Purchase");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 12, 12,
        1701, 1000000);
    MockTrader.initializeTrader();
    MockTrader.addCash(100000);
    object vehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    int startingCash = MockTrader.getCash();
    int startingStock = MarketPort.getLocalMarketStock(item);
    int startingBudget = MarketPort->getLocalMarketBudget(item);
    mapping preview = MarketPort->previewLocalMarketOrder(item, 2, "buy");
    int total = preview["total"];
    int price = MarketPort.getItemPrice(item);
    mapping allocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 2
    ]) ]);

    ExpectTrue(Service.processBuy(MockTrader, MarketPort, item, allocation,
        price), "The legacy purchase entry point should use settlement");
    ExpectEq(startingStock - 2, MarketPort.getLocalMarketStock(item));
    ExpectEq(2, vehicle->getCargoQuantity(item));
    ExpectEq(startingCash - total, MockTrader.getCash());
    ExpectEq(startingBudget + total, MarketPort->getLocalMarketBudget(item));
}

/////////////////////////////////////////////////////////////////////////////
void LegacyMarketSaleUsesAtomicSettlement()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Legacy Market Sale");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 0, 12,
        1701, 1000000);
    MockTrader.initializeTrader();
    object vehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    vehicle->addCargo(item, 2);
    int startingCash = MockTrader.getCash();
    int startingStock = MarketPort.getLocalMarketStock(item);
    int startingBudget = MarketPort->getLocalMarketBudget(item);
    mapping preview = MarketPort->previewLocalMarketOrder(item, 2, "sell");
    int total = preview["total"];
    int price = MarketPort.getItemPrice(item);
    mapping allocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 2
    ]) ]);

    ExpectTrue(Service.processSell(MockTrader, MarketPort, item, allocation,
        price), "The legacy sale entry point should use settlement");
    ExpectEq(startingStock + 2, MarketPort.getLocalMarketStock(item));
    ExpectEq(0, vehicle->getCargoQuantity(item));
    ExpectEq(startingCash + total, MockTrader.getCash());
    ExpectEq(startingBudget - total, MarketPort->getLocalMarketBudget(item));
}

/////////////////////////////////////////////////////////////////////////////
void NonLocalLegacyOrdersFailClosed()
{
    string item = "/lib/instances/items/materials/metal/iron.c";
    MockTrader.initializeTrader();
    MockTrader.addCash(1000);
    object vehicle = MockTrader.addVehicle("wagon",
        MockPort.getPortName());
    vehicle->addCargo(item, 2);
    MockPort.setTestItemPrice(item, 100);
    mapping allocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 1
    ]) ]);
    int startingCash = MockTrader.getCash();

    ExpectFalse(Service.processBuy(MockTrader, MockPort, item, allocation,
        100), "A non-local purchase without an atomic ledger must fail");
    ExpectFalse(Service.processSell(MockTrader, MockPort, item, allocation,
        100), "A non-local sale without an atomic ledger must fail");

    string tradedItem = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Unsupported Legacy Market");
    MarketPort->configureLocalMarketItemWithBudget(tradedItem, 0.85, 12, 12,
        1701, 1000000);
    object unsupportedVehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    unsupportedVehicle->addCargo(item, 2);
    mapping unsupportedAllocation = ([ "Wagon #2": ([
        "object": unsupportedVehicle,
        "quantity": 1
    ]) ]);

    ExpectFalse(Service.processBuy(MockTrader, MarketPort, item,
        unsupportedAllocation, 0),
        "A local market must reject an unconfigured commodity");
    ExpectFalse(Service.processSell(MockTrader, MarketPort, item,
        unsupportedAllocation, 0),
        "A local market must reject unsupported commodity sales");
    ExpectEq(startingCash, MockTrader.getCash(),
        "Rejected orders must not change trader cash");
    ExpectEq(2, vehicle->getCargoQuantity(item),
        "Rejected orders must not change vehicle cargo");
    ExpectEq(2, unsupportedVehicle->getCargoQuantity(item),
        "Unsupported orders must not change cargo");
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketPurchaseSettlesExactlyOnce()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Trading Service Market Purchase");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 12, 12,
        1701,
        1000000);
    MockTrader.initializeTrader();
    MockTrader.addCash(100000);
    object vehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    mapping quote = Service.quoteLocalMarketOrder(MarketPort, item, 2,
        "buy");
    int startingCash = MockTrader.getCash();
    int startingStock = MarketPort.getLocalMarketStock(item);
    int startingBudget = MarketPort->getLocalMarketBudget(item);
    mapping allocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 2
    ]) ]);

    int result = Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], allocation);
    ExpectTrue(result, "A fresh local-market quote should settle");
    ExpectEq(startingStock - 2, MarketPort.getLocalMarketStock(item),
        "The purchase should consume shared market stock");
    ExpectEq(2, vehicle->getCargoQuantity(item),
        "The purchase should deliver the quoted units");
    ExpectEq(startingCash - quote["total"], MockTrader.getCash(),
        "The purchase should charge the whole-order quote");
    ExpectEq(startingBudget + quote["total"],
        MarketPort->getLocalMarketBudget(item),
        "A player purchase credits the finite merchant budget");

    result = Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], allocation);
    ExpectTrue(result,
        "A retry should return its durable receipt without applying twice");
    ExpectEq(startingStock - 2, MarketPort.getLocalMarketStock(item),
        "A duplicate settlement must not consume more stock");
    ExpectEq(2, vehicle->getCargoQuantity(item),
        "A duplicate settlement must not deliver more cargo");
    ExpectEq(startingCash - quote["total"], MockTrader.getCash(),
        "A duplicate settlement must not charge again");
    ExpectEq(startingBudget + quote["total"],
        MarketPort->getLocalMarketBudget(item),
        "A replay must not credit the merchant budget twice");
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketOrderRecoversLostCommitResponseFromReceipt()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Trading Service Lost Response");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 12, 12,
        1701,
        1000000);
    MockTrader.initializeTrader();
    MockTrader.addCash(100000);
    object vehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    mapping quote = Service.quoteLocalMarketOrder(MarketPort, item, 2,
        "buy");
    mapping allocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 2
    ]) ]);
    int startingCash = MockTrader.getCash();
    int startingStock = MarketPort.getLocalMarketStock(item);
    MockTrader->loseLocalMarketSettlementResponseForTest(1);

    ExpectTrue(Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], allocation),
        "A lost response should be recovered from the committed receipt");
    ExpectEq(startingStock - 2, MarketPort.getLocalMarketStock(item));
    ExpectEq(2, vehicle->getCargoQuantity(item));
    ExpectEq(startingCash - quote["total"], MockTrader.getCash());

    ExpectTrue(Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], ([])),
        "A reconnect retry must resolve without ephemeral quote state");
    ExpectEq(startingStock - 2, MarketPort.getLocalMarketStock(item));
    ExpectEq(2, vehicle->getCargoQuantity(item));
    ExpectEq(startingCash - quote["total"], MockTrader.getCash());
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketPersistenceFailureRollsBackTraderChanges()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Trading Service Failed Settlement");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 12, 12,
        1701,
        1000000);
    MockTrader.initializeTrader();
    MockTrader.addCash(100000);
    object vehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    mapping quote = Service.quoteLocalMarketOrder(MarketPort, item, 2,
        "buy");
    mapping allocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 2
    ]) ]);
    int startingCash = MockTrader.getCash();
    int startingStock = MarketPort.getLocalMarketStock(item);
    MockTrader->failLocalMarketSettlementForTest(1);

    ExpectFalse(Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], allocation),
        "A failed atomic persistence operation must reject the order");
    ExpectEq(startingStock, MarketPort.getLocalMarketStock(item));
    ExpectEq(0, vehicle->getCargoQuantity(item));
    ExpectEq(startingCash, MockTrader.getCash());
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketSaleReplayPreservesCargoCashAndStock()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Trading Service Market Sale");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 0, 12,
        1701,
        1000000);
    MockTrader.initializeTrader();
    object vehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    vehicle->addCargo(item, 3);
    mapping quote = Service.quoteLocalMarketOrder(MarketPort, item, 3,
        "sell");
    mapping allocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 3
    ]) ]);
    int startingCash = MockTrader.getCash();
    int startingStock = MarketPort.getLocalMarketStock(item);
    int startingBudget = MarketPort.getLocalMarketBudget(item);

    ExpectTrue(Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], allocation));
    ExpectEq(startingStock + 3, MarketPort.getLocalMarketStock(item));
    ExpectEq(0, vehicle->getCargoQuantity(item));
    ExpectEq(startingCash + quote["total"], MockTrader.getCash());
    ExpectEq(startingBudget - quote["total"],
        MarketPort.getLocalMarketBudget(item),
        "A player sale debits the finite merchant budget");

    ExpectTrue(Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], allocation));
    ExpectEq(startingStock + 3, MarketPort.getLocalMarketStock(item));
    ExpectEq(0, vehicle->getCargoQuantity(item));
    ExpectEq(startingCash + quote["total"], MockTrader.getCash());
    ExpectEq(startingBudget - quote["total"],
        MarketPort.getLocalMarketBudget(item),
        "A replay must not debit the merchant budget twice");
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketRejectsSalesWhenMerchantBudgetIsExhausted()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Trading Service Empty Merchant Budget");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 0, 12,
        1701, 0);
    MockTrader.initializeTrader();
    object vehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    vehicle->addCargo(item, 1);

    mapping quote = Service.quoteLocalMarketOrder(MarketPort, item, 1,
        "sell");
    mapping allocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 1
    ]) ]);

    ExpectEq(0, sizeof(quote),
        "A quote exceeding the merchant's persisted budget is rejected");
    ExpectFalse(Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], allocation),
        "An exhausted market cannot settle a player sale");
    ExpectEq(0, MarketPort->getLocalMarketBudget(item));
    ExpectEq(0, MarketPort->getLocalMarketStock(item));
    ExpectEq(0, MockTrader.getCash());
    ExpectEq(1, vehicle->getCargoQuantity(item));
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketRejectsRemoteAllocationWithoutPartialPurchase()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Trading Service Remote Market");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 12, 12,
        1701,
        1000000);
    MockTrader.initializeTrader();
    MockTrader.addCash(100000);
    object localVehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    object remoteVehicle = MockTrader.addVehicle("wagon", "Other Port");
    mapping quote = Service.quoteLocalMarketOrder(MarketPort, item, 2,
        "buy");
    mapping allocation = ([
        "Wagon #1": ([ "object": localVehicle, "quantity": 1 ]),
        "Wagon #2": ([ "object": remoteVehicle, "quantity": 1 ])
    ]);
    int startingCash = MockTrader.getCash();
    int startingStock = MarketPort.getLocalMarketStock(item);
    int startingBudget = MarketPort.getLocalMarketBudget(item);

    int result = Service.processLocalMarketOrder(MockTrader, MarketPort,
        quote["id"], allocation);

    ExpectFalse(result,
        "A remote destination must reject the entire market order");
    ExpectEq(startingStock, MarketPort.getLocalMarketStock(item),
        "A rejected order must not consume market stock");
    ExpectEq(startingCash, MockTrader.getCash(),
        "A rejected order must not charge the trader");
    ExpectEq(startingBudget, MarketPort->getLocalMarketBudget(item),
        "A rejected order must not change the merchant budget");
    ExpectEq(0, localVehicle->getCargoQuantity(item),
        "A rejected order must not partially add local cargo");
    ExpectEq(0, remoteVehicle->getCargoQuantity(item),
        "A rejected order must not add cargo to the remote vehicle");
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketRejectsStaleOrderWithoutChangingTraderState()
{
    string item = "/lib/instances/items/materials/wood/oak.c";
    MarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    MarketPort->setPortName("Trading Service Market Stale");
    MarketPort->configureLocalMarketItemWithBudget(item, 0.85, 12, 12,
        1701,
        1000000);
    MockTrader.initializeTrader();
    MockTrader.addCash(100000);
    object vehicle = MockTrader.addVehicle("wagon",
        MarketPort.getPortName());
    mapping firstQuote = Service.quoteLocalMarketOrder(MarketPort, item, 1,
        "buy");
    mapping staleQuote = Service.quoteLocalMarketOrder(MarketPort, item, 1,
        "buy");
    mapping firstAllocation = ([ "Wagon #1": ([
        "object": vehicle,
        "quantity": 1
    ]) ]);
    int startingCash = MockTrader.getCash();
    int startingStock = MarketPort.getLocalMarketStock(item);
    int startingBudget = MarketPort->getLocalMarketBudget(item);

    ExpectTrue(Service.processLocalMarketOrder(MockTrader, MarketPort,
        firstQuote["id"], firstAllocation));
    int cashAfterFirstSettlement = MockTrader.getCash();
    int cargoAfterFirstSettlement = vehicle->getCargoQuantity(item);

    ExpectFalse(Service.processLocalMarketOrder(MockTrader, MarketPort,
        staleQuote["id"], firstAllocation),
        "A quote from an older inventory revision must be rejected");
    ExpectEq(startingStock - 1, MarketPort.getLocalMarketStock(item),
        "A stale quote must not further change stock");
    ExpectEq(cashAfterFirstSettlement, MockTrader.getCash(),
        "A stale quote must not charge the trader");
    ExpectEq(startingBudget + firstQuote["total"],
        MarketPort.getLocalMarketBudget(item),
        "A stale quote must not change the merchant budget");
    ExpectEq(cargoAfterFirstSettlement, vehicle->getCargoQuantity(item),
        "A stale quote must not add cargo");
    ExpectTrue(startingCash > cashAfterFirstSettlement);
}

/////////////////////////////////////////////////////////////////////////////
void DeclinedContractOfferIsHiddenOnlyFromThatTrader()
{
    Service->registerPort(MockPort);
    MockPort->addContract("decline-service-offer", ([
        "description": "Service Decline Test",
        "destination": "Far Port",
        "deadline": Service->generateDeadline(1000),
        "reward": 20,
        "item type": "metal",
        "quantity": 1
    ]));

    ExpectTrue(Service->declineContract(MockPlayer, "Mock Trading Port",
        "decline-service-offer"));
    ExpectFalse(member(MockPort->queryAvailableContracts(MockPlayer),
        "decline-service-offer"));
    ExpectTrue(member(MockPort->queryAvailableContracts(MockTrader),
        "decline-service-offer"),
        "Declining an offer must not remove it for other traders");
    ExpectFalse(Service->declineContract(MockPlayer, "Mock Trading Port",
        "decline-service-offer"),
        "A declined offer cannot be declined again");
    ExpectFalse(Service->declineContract(MockPlayer, "Unknown Port",
        "decline-service-offer"),
        "An offer cannot be declined through an unrelated port");

    MockPort->addContract("accepted-service-offer", ([
        "description": "Already Accepted",
        "destination": "Far Port",
        "deadline": Service->generateDeadline(1000),
        "reward": 20,
        "item type": "metal",
        "quantity": 1
    ]));
    ExpectTrue(Service->acceptContract(MockPlayer, "Mock Trading Port",
        "accepted-service-offer"));
    ExpectFalse(Service->declineContract(MockPlayer, "Mock Trading Port",
        "accepted-service-offer"),
        "An accepted contract is not a pending offer");
}

/////////////////////////////////////////////////////////////////////////////
void AbandoningUndeliveredContractReleasesOnlyItsReservations()
{
    Service->registerPort(MockPort);
    MockPort->addContract("abandon-service-offer", ([
        "description": "Service Abandon Test",
        "destination": "Far Port",
        "deadline": Service->generateDeadline(1000),
        "reward": 20,
        "item type": "metal",
        "quantity": 2
    ]));
    ExpectTrue(Service->acceptContract(MockPlayer, "Mock Trading Port",
        "abandon-service-offer"));

    string item = "/lib/instances/items/materials/metal/iron.c";
    object vehicle = MockPlayer->addVehicle("wagon", "Mock Trading Port");
    vehicle->addCargo(item, 3);
    ExpectTrue(MockPlayer->assignVehicleToTradeRun(
        "abandon-service-offer", vehicle));

    ExpectTrue(Service->abandonContract(MockPlayer,
        "abandon-service-offer"),
        "Abandonment should use the port registered on this service");
    ExpectFalse(member(MockPlayer->getActiveContracts(),
        "abandon-service-offer"),
        "Abandonment should remove the player's active contract");
    ExpectFalse(MockPort->hasAcceptedContract(MockPlayer->RealName(),
        "abandon-service-offer"),
        "Abandonment should release the port's contract reservation");
    ExpectFalse(objectp(MockPlayer->getVehicleForTradeRun(
        "abandon-service-offer")),
        "Abandonment should unassign the vehicle from its trade run");
    ExpectEq(3, vehicle->getCargoQuantity(item),
        "Abandoning a contract must not remove or recreate vehicle cargo");
    ExpectFalse(Service->abandonContract(MockPlayer,
        "abandon-service-offer"),
        "A canceled contract cannot be abandoned a second time");
}

/////////////////////////////////////////////////////////////////////////////
void AbandonRejectsPartialDeliveryAndUnknownContracts()
{
    Service->registerPort(MockPort);
    MockPort->addContract("partial-abandon-offer", ([
        "description": "Partial Abandon Test",
        "destination": "Far Port",
        "deadline": Service->generateDeadline(1000),
        "reward": 20,
        "item type": "metal",
        "quantity": 2
    ]));
    ExpectTrue(Service->acceptContract(MockPlayer, "Mock Trading Port",
        "partial-abandon-offer"));
    mapping contract = MockPlayer->getActiveContracts()[
        "partial-abandon-offer"] + ([]);
    contract["delivered"] = 1;
    MockPlayer->setActiveContract("partial-abandon-offer", contract);
    int cashBefore = MockPlayer->getCash();

    ExpectFalse(Service->abandonContract(MockPlayer,
        "partial-abandon-offer"),
        "A delivered shipment must not be erased by abandonment");
    ExpectFalse(Service->abandonContract(MockPlayer, "missing-contract"));
    ExpectEq(1, MockPlayer->getActiveContracts()[
        "partial-abandon-offer"]["delivered"]);
    ExpectEq(cashBefore, MockPlayer->getCash(),
        "Rejected abandonment must not change paid amounts");
    ExpectTrue(MockPort->hasAcceptedContract(MockPlayer->RealName(),
        "partial-abandon-offer"));
}

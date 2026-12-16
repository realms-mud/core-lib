//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

private object Database;
private object MarketData;
private object DataAccess;
private object RecurringPort;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    setRestoreCaller(this_object());
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database.PrepDatabase();
    MarketData = clone_object("/lib/services/tradingMarketDataService.c");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(MarketData))
    {
        destruct(MarketData);
    }
    if (objectp(DataAccess))
    {
        destruct(DataAccess);
    }
    if (objectp(Database))
    {
        destruct(Database);
    }
    if (objectp(RecurringPort))
    {
        destruct(RecurringPort);
    }
}

/////////////////////////////////////////////////////////////////////////////
void PlayerSettlementUsesTheRuntimeDomainRevision()
{
    string portName = "Revisioned Player Market";
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    string quoteId = "revisioned-player-market:first";
    mapping playerData = Database.Gorthaur();
    playerData["holdings"] = ([]);
    playerData["henchmen"] = ([]);
    playerData["trader"] = ([ "company": ([ "cash": 1000 ]) ]);

    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    DataAccess.savePlayerData(playerData);
    playerData = DataAccess.getPlayerData("gorthaur");
    mapping staleData = playerData + ([]);
    int startingRevision =
        to_int(playerData["runtime domain revision"]);

    MarketData.initializeLocalMarketStock(portName, commodity, 7, 10,
        8000);
    mapping settled = DataAccess.settleLocalMarketOrder(playerData,
        portName, commodity, quoteId, "buy", 2, 2000, 0, 7, 8000,
        10, 5, 10000);
    ExpectEq(1, settled["settled"]);
    ExpectEq(startingRevision + 1,
        playerData["runtime domain revision"]);

    mapping duplicate = DataAccess.settleLocalMarketOrder(playerData,
        portName, commodity, quoteId, "buy", 2, 2000, 0, 7, 8000,
        10, 5, 10000);
    ExpectEq(1, duplicate["settled"]);
    ExpectEq(startingRevision + 1,
        duplicate["runtime domain revision"]);

    playerData["trader"]["company"]["cash"] = 900;
    DataAccess.savePlayerData(playerData);
    ExpectEq(startingRevision + 2,
        playerData["runtime domain revision"]);

    mapping rejected = DataAccess.settleLocalMarketOrder(staleData,
        portName, commodity, "revisioned-player-market:stale", "buy",
        1, 1000, 1, 5, 10000, 10, 4, 11000);
    ExpectEq(0, rejected["settled"]);

    mapping market = MarketData.initializeLocalMarketStock(portName,
        commodity, 7, 10, 8000);
    ExpectEq(5, market["stock"]);
    ExpectEq(1, market["revision"]);
    ExpectEq(10000, market["budget"]);

    mapping receipt = DataAccess.queryLocalMarketSettlement("gorthaur",
        quoteId);
    ExpectEq(startingRevision + 1,
        receipt["runtime domain revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void DueWorkRecurringOrderAtomicallySavesMarketAndOwnerSnapshot()
{
    string portName = "Atomic Recurring Market";
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    mapping playerData = Database.Gorthaur();
    playerData["name"] = "recurringmarketowner";
    playerData["holdings"] = ([]);
    playerData["henchmen"] = ([]);
    playerData["trader"] = ([ "company": ([ "cash": 100000 ]) ]);
    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    DataAccess.savePlayerData(playerData);
    playerData = DataAccess.getPlayerData("recurringmarketowner");
    int startingRevision =
        to_int(playerData["runtime domain revision"]);

    MarketData.initializeLocalMarketStock(portName, commodity, 5, 10,
        1000000);
    RecurringPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    RecurringPort->setMarketDataServiceForTest(MarketData);
    RecurringPort->setPortName(portName);
    RecurringPort->configureLocalMarketItemWithBudget(commodity, 1.0, 5,
        10, 0, 1000000);
    mapping quote = RecurringPort->previewLocalMarketOrder(commodity, 1,
        "buy");

    int now = time();
    mapping company = playerData["trader"]["company"];
    company["cash"] = 100000;
    company["warehouses"] = ([
        portName: ([
            "capacity": 100,
            "inventory": ([]),
            "rent paid": now + 3600
        ])
    ]);
    company["recurring local market orders"] = ([
        "atomic-buy": ([
            "port": portName,
            "commodity": commodity,
            "action": "buy",
            "quantity": 1,
            "cadence": 3600,
            "next execution": now - 1,
            "unit price limit": quote["last unit price"],
            "total spend cap": 1000000,
            "spent": 0,
            "reserve stock": 0,
            "partial policy": "all-or-nothing",
            "status": "active",
            "last result": "Waiting for its first scheduled execution."
        ])
    ]);
    DataAccess.savePlayerData(playerData);
    playerData = DataAccess.getPlayerData("recurringmarketowner");
    startingRevision =
        to_int(playerData["runtime domain revision"]);

    string unauthorized = catch(DataAccess->
        settleRecurringLocalMarketOrderForDueWork(playerData, portName,
            commodity, "recurring-market:unauthorized", "buy", 1,
            quote["total"], quote["revision"], quote["stock"],
            quote["budget"], quote["target"], quote["stock"] - 1,
            quote["budget"] + quote["total"]); nolog);
    ExpectTrue(stringp(unauthorized) && sizeof(unauthorized),
        "Only the due-work service may use the offline settlement boundary");

    mapping result = getService("dueWork")->
        processRecurringLocalMarketOrdersForTesting(playerData,
            ({ RecurringPort }), now, DataAccess);
    mapping persisted = DataAccess.getPlayerData("recurringmarketowner");
    mapping savedCompany = persisted["trader"]["company"];
    mapping market = MarketData.initializeLocalMarketStock(portName,
        commodity, 5, 10, 1000000);

    ExpectEq(1, result["atomic committed"]);
    ExpectEq(startingRevision + 1,
        persisted["runtime domain revision"]);
    ExpectEq(100000 - quote["total"], savedCompany["cash"]);
    ExpectEq(1, savedCompany["warehouses"][portName]["inventory"]
        [commodity]);
    ExpectSubStringMatch("Filled 1 units",
        savedCompany["recurring local market orders"]["atomic-buy"]
            ["last result"]);
    ExpectEq(4, market["stock"]);
    ExpectEq(1, market["revision"]);
    ExpectEq(1000000 + quote["total"], market["budget"]);
}

/////////////////////////////////////////////////////////////////////////////
void CompetingPlayersCannotBuyTheSameFinalMarketLot()
{
    string portName = "Shared Market Competition";
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    mapping firstFirm = Database.Gorthaur();
    firstFirm["name"] = "marketfirmone";
    firstFirm["holdings"] = ([]);
    firstFirm["henchmen"] = ([]);
    firstFirm["trader"] = ([ "company": ([ "cash": 1000 ]) ]);

    mapping secondFirm = Database.Gorthaur();
    secondFirm["name"] = "marketfirmtwo";
    secondFirm["holdings"] = ([]);
    secondFirm["henchmen"] = ([]);
    secondFirm["trader"] = ([ "company": ([ "cash": 1000 ]) ]);

    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    DataAccess.savePlayerData(firstFirm);
    DataAccess.savePlayerData(secondFirm);
    firstFirm = DataAccess.getPlayerData("marketfirmone");
    secondFirm = DataAccess.getPlayerData("marketfirmtwo");
    MarketData.initializeLocalMarketStock(portName, commodity, 1, 1,
        2000);

    firstFirm["trader"]["company"]["cash"] = 0;
    mapping firstSettlement = DataAccess.settleLocalMarketOrder(firstFirm,
        portName, commodity, "shared-market:firm-one", "buy", 1, 1000,
        0, 1, 2000, 1, 0, 3000);
    ExpectEq(1, firstSettlement["settled"]);

    mapping staleSecondSettlement = DataAccess.settleLocalMarketOrder(
        secondFirm, portName, commodity, "shared-market:firm-two", "buy",
        1, 1000, 0, 1, 2000, 1, 0, 3000);
    ExpectEq(0, staleSecondSettlement["settled"],
        "A second firm cannot settle against the consumed lot");

    mapping restoredFirst = DataAccess.getPlayerData("marketfirmone");
    mapping restoredSecond = DataAccess.getPlayerData("marketfirmtwo");
    ExpectEq(0, restoredFirst["trader"]["company"]["cash"]);
    ExpectEq(1000, restoredSecond["trader"]["company"]["cash"]);

    destruct(MarketData);
    MarketData = clone_object("/lib/services/tradingMarketDataService.c");
    mapping restoredMarket = MarketData.initializeLocalMarketStock(
        portName, commodity, 1, 1, 2000);
    ExpectEq(0, restoredMarket["stock"]);
    ExpectEq(3000, restoredMarket["budget"]);
    ExpectEq(1, restoredMarket["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void CompetingPlayersCannotSpendTheSameFinalMarketBudget()
{
    string portName = "Shared Market Budget";
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    mapping firstFirm = Database.Gorthaur();
    firstFirm["name"] = "marketbudgetone";
    firstFirm["holdings"] = ([]);
    firstFirm["henchmen"] = ([]);
    firstFirm["trader"] = ([ "company": ([ "cash": 0 ]) ]);

    mapping secondFirm = Database.Gorthaur();
    secondFirm["name"] = "marketbudgettwo";
    secondFirm["holdings"] = ([]);
    secondFirm["henchmen"] = ([]);
    secondFirm["trader"] = ([ "company": ([ "cash": 0 ]) ]);

    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    DataAccess.savePlayerData(firstFirm);
    DataAccess.savePlayerData(secondFirm);
    firstFirm = DataAccess.getPlayerData("marketbudgetone");
    secondFirm = DataAccess.getPlayerData("marketbudgettwo");
    MarketData.initializeLocalMarketStock(portName, commodity, 0, 10,
        1000);

    firstFirm["trader"]["company"]["cash"] = 1000;
    mapping firstSettlement = DataAccess.settleLocalMarketOrder(firstFirm,
        portName, commodity, "shared-budget:firm-one", "sell", 1, 1000,
        0, 0, 1000, 10, 1, 0);
    ExpectEq(1, firstSettlement["settled"]);

    mapping staleSecondSettlement = DataAccess.settleLocalMarketOrder(
        secondFirm, portName, commodity, "shared-budget:firm-two", "sell",
        1, 1000, 0, 0, 1000, 10, 1, 0);
    ExpectEq(0, staleSecondSettlement["settled"],
        "A second firm cannot spend the same merchant budget");

    mapping restoredFirst = DataAccess.getPlayerData("marketbudgetone");
    mapping restoredSecond = DataAccess.getPlayerData("marketbudgettwo");
    ExpectEq(1000, restoredFirst["trader"]["company"]["cash"]);
    ExpectEq(0, restoredSecond["trader"]["company"]["cash"]);

    destruct(MarketData);
    MarketData = clone_object("/lib/services/tradingMarketDataService.c");
    mapping restoredMarket = MarketData.initializeLocalMarketStock(
        portName, commodity, 0, 10, 1000);
    ExpectEq(1, restoredMarket["stock"]);
    ExpectEq(0, restoredMarket["budget"]);
    ExpectEq(1, restoredMarket["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void PlayerAndNpcMarketFlowsReconcileAfterRestart()
{
    string portName = "Market Ledger Reconciliation";
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    string quoteId = "market-ledger:player-purchase";
    mapping playerData = Database.Gorthaur();
    playerData["name"] = "marketledger";
    playerData["holdings"] = ([]);
    playerData["henchmen"] = ([]);
    playerData["trader"] = ([ "company": ([ "cash": 1000 ]) ]);

    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    DataAccess.savePlayerData(playerData);
    playerData = DataAccess.getPlayerData("marketledger");
    MarketData.initializeLocalMarketStock(portName, commodity, 1, 10,
        2000);

    playerData["trader"]["company"]["cash"] = 0;
    mapping settlement = DataAccess.settleLocalMarketOrder(playerData,
        portName, commodity, quoteId, "buy", 1, 1000, 0, 1, 2000, 10, 0,
        3000);
    ExpectEq(1, settlement["settled"]);
    mapping receipt = DataAccess.queryLocalMarketSettlement("marketledger",
        quoteId);
    ExpectEq(1000, receipt["total"]);
    ExpectEq(0, receipt["stock"]);
    ExpectEq(1, receipt["revision"]);

    MarketData.configureLocalMarketSchedule(portName, commodity, 2, 1,
        10, 4000, 50, 100);
    mapping scheduled = MarketData.advanceLocalMarketSchedule(portName,
        commodity, 110, 1);
    ExpectEq(1, scheduled["periods advanced"]);
    ExpectEq(1, scheduled["stock"]);
    ExpectEq(3050, scheduled["budget"]);

    destruct(MarketData);
    MarketData = clone_object("/lib/services/tradingMarketDataService.c");
    mapping restored = MarketData.advanceLocalMarketSchedule(portName,
        commodity, 110, 1);
    ExpectEq(0, restored["periods advanced"]);
    ExpectEq(1, restored["stock"]);
    ExpectEq(3050, restored["budget"]);
    ExpectEq(2, restored["revision"]);
    ExpectEq(2, restored["cumulative npc restocked"]);
    ExpectEq(1, restored["cumulative npc consumed"]);
    mapping restoredPlayer = DataAccess.getPlayerData("marketledger");
    ExpectEq(0, restoredPlayer["trader"]["company"]["cash"]);
}

/////////////////////////////////////////////////////////////////////////////
void ContractDeliveryReceiptCommitsThePlayerSnapshotExactlyOnce()
{
    mapping playerData = Database.Gorthaur();
    playerData["holdings"] = ([]);
    playerData["henchmen"] = ([]);
    playerData["trader"] = ([
        "trader": ([
            "company": ([
                "cash": 1000,
                "active contracts": ([
                    "iron-run": ([ "delivered": 1 ])
                ])
            ]),
            "experience": 80,
            "vehicles": ({ ([
                "id": "vehicle-0",
                "item data": "vehicle cargo: iron=1",
                "current structure": 100
            ]) })
        ])
    ]);

    DataAccess = clone_object("/lib/modules/secure/dataAccess.c");
    DataAccess.savePlayerData(playerData);
    playerData = DataAccess.getPlayerData("gorthaur");
    int startingRevision =
        to_int(playerData["runtime domain revision"]);

    mapping stagedTrader = playerData["trader"]["trader"];
    stagedTrader["company"]["cash"] = 1075;
    m_delete(stagedTrader["company"]["active contracts"], "iron-run");
    stagedTrader["experience"] = 30;
    stagedTrader["vehicles"][0]["item data"] = "vehicle cargo: iron=0";
    playerData["trader"]["trader"] = stagedTrader;

    mapping settled = DataAccess.settleContractDelivery(playerData,
        "contract-delivery:iron-run:1:1:0,1,", "iron-run", 1, 1, 2, 75, 1);
    ExpectEq(1, settled["settled"]);
    ExpectEq(startingRevision + 1,
        playerData["runtime domain revision"]);

    mapping duplicate = DataAccess.settleContractDelivery(playerData,
        "contract-delivery:iron-run:1:1:0,1,", "iron-run", 1, 1, 2, 75, 1);
    ExpectEq(1, duplicate["settled"],
        "The same delivery operation returns its durable receipt");
    ExpectEq(startingRevision + 1,
        duplicate["runtime domain revision"],
        "A receipt replay does not advance the snapshot revision twice");

    mapping restored = DataAccess.getPlayerData("gorthaur");
    mapping restoredTrader = restored["trader"]["trader"];
    ExpectEq(1075, restoredTrader["company"]["cash"]);
    ExpectFalse(member(restoredTrader["company"]["active contracts"],
        "iron-run"));
    ExpectEq(30, restoredTrader["experience"]);
    ExpectEq("vehicle cargo: iron=0",
        restoredTrader["vehicles"][0]["item data"]);
}

/////////////////////////////////////////////////////////////////////////////
void MarketStockSurvivesServiceReinitializationAndSettlesOnce()
{
    string portName = "Durable Market Test Port";
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    string quoteId = "durable-market-test-port:oak:0:1";

    mapping first = MarketData.initializeLocalMarketStock(portName,
        commodity, 7, 10, 8000);
    ExpectEq(7, first["stock"]);
    ExpectEq(10, first["target"]);
    ExpectEq(8000, first["budget"]);
    ExpectEq(0, first["revision"]);

    mapping initializedAgain = MarketData.initializeLocalMarketStock(
        lower_case(portName), commodity, 3, 5, 6000);
    ExpectEq(7, initializedAgain["stock"],
        "Configured stock is only used for first initialization");
    ExpectEq(10, initializedAgain["target"],
        "Configured target is only used for first initialization");

    mapping settlement = MarketData.settleLocalMarketStock(portName,
        commodity, quoteId, "buy", 2, 2000, 0, 7, 8000, 10, 5, 10000);
    ExpectEq(1, settlement["settled"]);
    ExpectEq(5, settlement["stock"]);
    ExpectEq(10, settlement["target"]);
    ExpectEq(1, settlement["revision"]);

    mapping duplicate = MarketData.settleLocalMarketStock(portName,
        commodity, quoteId, "buy", 2, 2000, 0, 7, 8000, 10, 5, 10000);
    ExpectEq(0, duplicate["settled"],
        "A repeated or stale settlement must not be reported as success");
    ExpectEq(5, duplicate["stock"]);
    ExpectEq(10000, duplicate["budget"]);
    ExpectEq(1, duplicate["revision"]);

    destruct(MarketData);
    MarketData = clone_object("/lib/services/tradingMarketDataService.c");
    mapping afterRestart = MarketData.initializeLocalMarketStock(
        portName, commodity, 12, 12, 9000);
    ExpectEq(5, afterRestart["stock"],
        "A fresh service instance must reload settled market stock");
    ExpectEq(10, afterRestart["target"],
        "A fresh service instance must preserve the initial target");
    ExpectEq(10000, afterRestart["budget"],
        "A fresh service instance must preserve the credited budget");
    ExpectEq(1, afterRestart["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void MarketStocksAreScopedToCanonicalPortAndCommodity()
{
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    mapping firstPort = MarketData.initializeLocalMarketStock("North Port",
        commodity, 4, 8, 3000);
    mapping samePort = MarketData.initializeLocalMarketStock("north port",
        commodity, 6, 9, 4000);
    mapping otherPort = MarketData.initializeLocalMarketStock("South Port",
        commodity, 2, 5, 2000);
    mapping otherCommodity = MarketData.initializeLocalMarketStock(
        "North Port", "/lib/instances/items/materials/wood/pine.c", 3, 7,
        1000);

    ExpectEq(4, firstPort["stock"]);
    ExpectEq(4, samePort["stock"],
        "Port identity is case-canonical and does not reseed existing stock");
    ExpectEq(2, otherPort["stock"]);
    ExpectEq(3, otherCommodity["stock"]);
}

/////////////////////////////////////////////////////////////////////////////
void MarketSettlementRejectsOutOfRangeStockWithoutChangingState()
{
    string portName = "Bounded Market Test Port";
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    MarketData.initializeLocalMarketStock(portName, commodity, 4, 8, 5000);

    mapping rejected = MarketData.settleLocalMarketStock(portName,
        commodity, "bounded-market-test:quote:1", "buy", 1, 1000, 0, 4,
        5000, 8, 9, 6000);

    ExpectEq(0, rejected["settled"]);
    ExpectEq(4, rejected["stock"]);
    ExpectEq(5000, rejected["budget"]);
    ExpectEq(0, rejected["revision"]);
}

/////////////////////////////////////////////////////////////////////////////
void ScheduledMarketStockAdvancesWithinCapsAndSurvivesRestart()
{
    string portName = "Scheduled Market Test Port";
    string commodity = "/lib/instances/items/materials/wood/oak.c";

    MarketData.initializeLocalMarketStock(portName, commodity, 4, 10, 90);
    mapping configured = MarketData.configureLocalMarketSchedule(portName,
        commodity, 3, 2, 10, 130, 15, 100);
    ExpectEq(1, configured["configured"]);
    ExpectEq(100, configured["last schedule time"]);

    mapping capped = MarketData.advanceLocalMarketSchedule(portName,
        commodity, 155, 2);
    ExpectEq(2, capped["periods advanced"]);
    ExpectEq(6, capped["stock"]);
    ExpectEq(10, capped["target"]);
    ExpectEq(130, capped["budget"]);
    ExpectEq(2, capped["revision"]);
    ExpectEq(120, capped["last schedule time"]);
    ExpectEq(6, capped["cumulative npc restocked"]);
    ExpectEq(4, capped["cumulative npc consumed"]);

    mapping completed = MarketData.advanceLocalMarketSchedule(portName,
        commodity, 155, 1000);
    ExpectEq(3, completed["periods advanced"]);
    ExpectEq(8, completed["stock"]);
    ExpectEq(130, completed["budget"],
        "NPC consumption credits stop at the configured budget limit");
    ExpectEq(5, completed["revision"]);
    ExpectEq(150, completed["last schedule time"]);
    ExpectEq(14, completed["cumulative npc restocked"]);
    ExpectEq(10, completed["cumulative npc consumed"]);

    mapping replay = MarketData.advanceLocalMarketSchedule(portName,
        commodity, 155, 1000);
    ExpectEq(0, replay["periods advanced"]);
    ExpectEq(5, replay["revision"]);
    ExpectEq(150, replay["last schedule time"]);
    ExpectEq(14, replay["cumulative npc restocked"]);
    ExpectEq(10, replay["cumulative npc consumed"]);

    destruct(MarketData);
    MarketData = clone_object("/lib/services/tradingMarketDataService.c");
    mapping afterRestart = MarketData.advanceLocalMarketSchedule(portName,
        commodity, 155, 1000);
    ExpectEq(0, afterRestart["periods advanced"]);
    ExpectEq(8, afterRestart["stock"]);
    ExpectEq(5, afterRestart["revision"]);
    ExpectEq(150, afterRestart["last schedule time"]);
    ExpectEq(14, afterRestart["cumulative npc restocked"]);
    ExpectEq(10, afterRestart["cumulative npc consumed"]);

    string error = catch(MarketData.advanceLocalMarketSchedule(portName,
        commodity, 200, 1001); nolog);
    ExpectTrue(stringp(error) && sizeof(error),
        "Schedule processing rejects an excessive period cap");

    error = catch(MarketData.configureLocalMarketSchedule(portName,
        commodity, 1, 1, 0, 100, 1, 200); nolog);
    ExpectTrue(stringp(error),
        "Schedule configuration rejects a non-positive interval");
}

/////////////////////////////////////////////////////////////////////////////
void PortReloadsDurableStockAfterReinitialization()
{
    string portName = "Port Restart Persistence Test";
    string commodity = "/lib/instances/items/materials/wood/oak.c";
    object firstPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    firstPort->setMarketDataServiceForTest(MarketData);
    firstPort->setPortName(portName);
    firstPort->configureLocalMarketItemWithBudget(commodity, 0.85, 8, 10, 0,
        50000);

    mapping quote = firstPort->quoteLocalMarketOrder(commodity, 2, "buy");
    ExpectTrue(firstPort->settleLocalMarketQuoteForTest(quote["id"]));
    ExpectEq(6, firstPort->getLocalMarketStock(commodity));
    int settledBudget = firstPort->getLocalMarketBudget(commodity);
    destruct(firstPort);

    object restartedPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    restartedPort->setMarketDataServiceForTest(MarketData);
    restartedPort->setPortName(portName);
    restartedPort->configureLocalMarketItemWithBudget(commodity, 0.85, 9,
        10, 0,
        40000);

    ExpectEq(6, restartedPort->getLocalMarketStock(commodity),
        "Port setup must reload stock rather than applying defaults");
    ExpectEq(settledBudget,
        restartedPort->getLocalMarketBudget(commodity),
        "Port setup must reload merchant budget rather than reseeding it");
    mapping restartedQuote = restartedPort->quoteLocalMarketOrder(commodity,
        1, "buy");
    ExpectEq(1, restartedQuote["revision"]);
    destruct(restartedPort);
}

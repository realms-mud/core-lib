//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

private object Database;
private object MarketData;
private object DataAccess;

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

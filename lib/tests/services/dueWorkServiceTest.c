//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
#define RESOURCE_SITE_WEEK_SECONDS (7 * 24 * 60 * 60)

inherit "/lib/tests/framework/testFixture.c";

object Player;
object Recovered;
object Selector;
object OriginPort;
object DestinationPort;
object SchedulePort;
object RecurringMarketPort;
object RecurringMarketAccess;
private string recurringOak =
    "/lib/instances/items/materials/wood/oak.c";

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "playerSnapshot", "departedJourney",
        "pendingVehicleComponentSnapshot", "restoreVehicleRecordForTest",
        "resourceSiteOrder", "setupRecurringMarket",
        "recurringMarketOrder", "recurringMarketSnapshot",
        "processRecurringOrder" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("duework%d%d", time(), random(1000000000)));
    Player->addPlayerHolding("eledhel trading post");
    Player->initializeTrader();
    Player->setCurrentLocation("Eledhel");
}

/////////////////////////////////////////////////////////////////////////////
private mapping playerSnapshot()
{
    mapping domains = Player->snapshotDomainsForTest();
    mapping trader = Player->snapshotTraderForTest();

    return ([
        "holdings": domains["holdings"],
        "henchmen": domains["henchmen"],
        "trader": trader["trader"],
        "runtime domain revision": 0
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping resourceSiteOrder(string siteIdentity, int reserve,
    int capacity)
{
    return ([
        "version": 1,
        "site identity": siteIdentity,
        "site key": "test-coppice",
        "resource id": "test-wood",
        "resource name": "wood",
        "product": "/lib/instances/items/materials/wood/ash.c",
        "worker role": "forester",
        "source total": reserve,
        "source remaining": reserve,
        "quantity per hour": 3,
        "stock": 0,
        "capacity": capacity,
        "last processed": time() - 20 * 3600,
        "tool requirement configured": 1,
        "assigned workers": ([ "forester": 0, "foreman": 0 ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping departedJourney(int arrivalMinute)
{
    object vehicle = Player->addVehicle("caravel", "Eledhel");
    mapping blueprint =
        getService("vehicle")->queryVehicleBlueprint("caravel");
    vehicle->initializeVehicle(blueprint);

    mapping routeInfo = ([
        "type": "maritime",
        "days": 0,
        "danger": 0
    ]);
    string requestId = sprintf("due-journey-%d-%d", time(),
        random(1000000000));
    getService("travel")->beginJourney(Player, requestId, "Eledhel",
        "Ethyl-Tirath", routeInfo, 0, vehicle, ([]));
    mapping snapshot = playerSnapshot();
    snapshot["trader"]["company"]["journey"]["arrival minute"] =
        arrivalMinute;
    return snapshot;
}

/////////////////////////////////////////////////////////////////////////////
private mapping pendingVehicleComponentSnapshot(int completion)
{
    object vehicle = Player->addVehicle("wagon", "eledhel trading post");
    vehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("wagon"));
    vehicle->set("pending construction", ([
        "cargo1": ([
            "component": "wagon cargo bed",
            "construction started": time() - 60,
            "construction completion": completion,
            "materials": ([ "wood": "oak" ]),
            "workers": ([
                "builder": ([
                    "pending-worker": ([
                        "object": Player,
                        "worker id": "pending-worker",
                        "worker name": "Pending Component Worker",
                        "level": 1
                    ])
                ])
            ])
        ])
    ]));
    return playerSnapshot();
}

/////////////////////////////////////////////////////////////////////////////
private object restoreVehicleRecordForTest(mapping record)
{
    object vehicle = clone_object("/lib/items/vehicle.c");
    vehicle->set("all", record["item data"]);
    vehicle->set("current structure", record["current structure"]);
    return vehicle;
}

/////////////////////////////////////////////////////////////////////////////
private void setupRecurringMarket(int stock, int target, int budget)
{
    if (objectp(RecurringMarketPort))
    {
        destruct(RecurringMarketPort);
    }
    if (objectp(RecurringMarketAccess))
    {
        destruct(RecurringMarketAccess);
    }
    RecurringMarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    RecurringMarketPort->setPortName(sprintf("Due Work Market %d",
        random(1000000000)));
    RecurringMarketPort->configureLocalMarketItemWithBudget(recurringOak,
        1.0, stock, target, 0, budget);
    RecurringMarketAccess = clone_object(
        "/lib/tests/support/services/"
        "mockRecurringLocalMarketDataAccess.c");
    RecurringMarketAccess->seedMarket(
        RecurringMarketPort->getPortName(), recurringOak, ([
            "stock": stock,
            "target": target,
            "budget": budget,
            "revision": 0
        ]));
}

/////////////////////////////////////////////////////////////////////////////
private mapping recurringMarketOrder(string action, int quantity,
    string policy, int priceLimit, int spendCap, int reserve, int nextRun)
{
    return ([
        "port": RecurringMarketPort->getPortName(),
        "commodity": recurringOak,
        "action": action,
        "quantity": quantity,
        "cadence": 3600,
        "next execution": nextRun,
        "unit price limit": priceLimit,
        "total spend cap": spendCap,
        "spent": 0,
        "reserve stock": reserve,
        "partial policy": policy,
        "status": "active",
        "last result": "Waiting for its first scheduled execution."
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private mapping recurringMarketSnapshot(string orderId, mapping order,
    int cash, int warehouseStock, int leaseExpiry)
{
    mapping snapshot = playerSnapshot();
    snapshot["name"] = "duework-recurring-test";
    mapping company = snapshot["trader"]["company"];
    company["cash"] = cash;
    company["warehouses"][order["port"]] = ([
        "capacity": 100,
        "inventory": warehouseStock > 0 ?
            ([ recurringOak: warehouseStock ]) : ([]),
        "rent paid": leaseExpiry
    ]);
    company["recurring local market orders"] = ([ orderId: order ]);
    return snapshot;
}

/////////////////////////////////////////////////////////////////////////////
private mapping processRecurringOrder(mapping snapshot, int now)
{
    return getService("dueWork")->
        processRecurringLocalMarketOrdersForTesting(snapshot,
            ({ RecurringMarketPort }), now, RecurringMarketAccess);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineResourceSiteProductionIsBoundedFiniteAndReplaySafe()
{
    string siteIdentity =
        "/areas/test-resource-sites/region.c|2x5|test-coppice|test-wood";
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object forester = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Coppice Worker",
        "type": "forester",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Coppice Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    Player->seedDomainResourceSiteWorkOrderForTest("eledhel trading post",
        siteIdentity, resourceSiteOrder(siteIdentity, 5, 50));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "eledhel trading post", siteIdentity,
        forester->rosterId()));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "eledhel trading post", siteIdentity,
        foreman->rosterId()));
    mapping assignedOrder = Player->getDomainResourceSiteWorkOrder(
        "eledhel trading post", siteIdentity);
    ExpectTrue(getService("dueWork")->domainResourceSiteWorkOrderIsStaffed(
        "eledhel trading post", siteIdentity, assignedOrder,
        Player->getDomainHenchmenForService(), Player),
        "A site without an equipment limiter needs no tool");
    Player->setDomainResourceSiteProductionTimeForTest(
        "eledhel trading post", siteIdentity, time() - 20 * 3600);

    mapping snapshot = playerSnapshot();
    mapping first = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    mapping replay = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    mapping firstOrder = first["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];
    mapping replayOrder = replay["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];

    ExpectTrue(first["success"]);
    ExpectEq(5, firstOrder["stock"],
        "Offline production consumes no more than the finite reserve");
    ExpectEq(0, firstOrder["source remaining"]);
    ExpectEq(firstOrder["stock"], replayOrder["stock"],
        "Replaying an uncommitted snapshot does not duplicate production");
    ExpectEq(firstOrder["last processed"], replayOrder["last processed"]);

    mapping cappedSnapshot = deep_copy(first["data"]);
    cappedSnapshot["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["source remaining"] = 50;
    cappedSnapshot["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["capacity"] = 4;
    cappedSnapshot["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity]["stock"] = 0;
    mapping capped = getService("dueWork")->
        processDueWorkSnapshotForTesting(cappedSnapshot,
            getService("environment")->worldMinute());
    mapping cappedOrder = capped["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];
    ExpectEq(4, cappedOrder["stock"]);
    ExpectEq(4, cappedOrder["capacity"]);
    ExpectTrue(capped["changed"]);
}

/////////////////////////////////////////////////////////////////////////////
void ExpiredResourceSiteHirelingCannotProduceOffline()
{
    string siteIdentity =
        "/areas/test-resource-sites/region.c|2x5|test-coppice|test-wood";
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object forester = Player->addHenchman("eledhel trading post", ([
        "name": "Expired Coppice Worker",
        "type": "forester",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle",
        "cost": 1,
        "duration": 0
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Coppice Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    Player->seedDomainResourceSiteWorkOrderForTest("eledhel trading post",
        siteIdentity, resourceSiteOrder(siteIdentity, 50, 50));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "eledhel trading post", siteIdentity,
        forester->rosterId()));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "eledhel trading post", siteIdentity,
        foreman->rosterId()));
    ExpectTrue(forester->isHirelingExpired(),
        "The test worker's zero-duration retainer has expired");

    mapping workOrder = Player->getDomainResourceSiteWorkOrder(
        "eledhel trading post", siteIdentity);
    ExpectFalse(getService("dueWork")->domainResourceSiteWorkOrderIsStaffed(
        "eledhel trading post", siteIdentity, workOrder,
        Player->getDomainHenchmenForService(), Player),
        "An expired hireling cannot staff resource-site production");

    mapping taskMenu = getService("domain")->getTaskMenu(Player,
        "eledhel trading post");
    string statusDescriptions = "";
    foreach (string key, mapping option in taskMenu)
    {
        if (option["type"] == "status" &&
            stringp(option["description"]))
        {
            statusDescriptions += option["description"];
        }
    }
    ExpectSubStringMatch("assigned staff have an expired retainer",
        statusDescriptions);

    Player->setDomainResourceSiteProductionTimeForTest(
        "eledhel trading post", siteIdentity, time() - 20 * 3600);
    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(playerSnapshot(),
            getService("environment")->worldMinute());
    mapping processedOrder = result["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];
    ExpectEq(0, processedOrder["stock"],
        "Offline processing does not produce with an expired worker");
    ExpectEq(50, processedOrder["source remaining"],
        "Blocked offline processing preserves the source reserve");
}

/////////////////////////////////////////////////////////////////////////////
void ExpiredMiningCompanyHirelingCannotProduceOffline()
{
    Player->seedDomainUpgradeForTest("eledhel trading post", "trading",
        "mining company");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object dueWork = getService("dueWork");
    dueWork->reconcileDomainProductionForPlayer(Player, 0);

    object miner = Player->addHenchman("eledhel trading post", ([
        "name": "Expired Mine Worker",
        "type": "miner",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle",
        "cost": 1,
        "duration": 0
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Mine Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object domainService = getService("domain");
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", miner->rosterId()));
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", foreman->rosterId()));
    mapping workOrder = Player->getDomainHoldingsForService()
        ["eledhel trading post"]["facility work orders"]
        ["mining company"];
    ExpectFalse(dueWork->domainFacilityWorkOrderIsStaffed(
        "eledhel trading post", workOrder,
        Player->getDomainHenchmenForService(), Player),
        "An expired hireling cannot staff mining-company production");
    mapping taskMenu = domainService->getTaskMenu(Player,
        "eledhel trading post");
    string statusDescriptions = "";
    foreach (string key, mapping option in taskMenu)
    {
        if (option["type"] == "status" &&
            stringp(option["description"]))
        {
            statusDescriptions += option["description"];
        }
    }
    ExpectSubStringMatch("assigned staff have an expired retainer",
        statusDescriptions);

    int now = time();
    Player->setDomainFacilityProductionTimeForTest(
        "eledhel trading post", now - 20 * 3600);
    mapping result = dueWork->processDueWorkSnapshotForTesting(
        playerSnapshot(), getService("environment")->worldMinute());
    mapping processedOrder = result["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    ExpectEq(0, processedOrder["stock"],
        "Offline mining does not produce with an expired worker");
    ExpectEq(12, processedOrder["source remaining"],
        "Blocked offline mining preserves the source reserve");
}

/////////////////////////////////////////////////////////////////////////////
void RecurringBuyHonorsPriceAndLifetimeSpendCaps()
{
    int now = time();
    setupRecurringMarket(10, 10, 1000000);
    mapping reference = RecurringMarketPort->previewLocalMarketOrder(
        recurringOak, 1, "buy");
    mapping order = recurringMarketOrder("buy", 1, "all-or-nothing",
        reference["last unit price"] - 1, 1000000, 0, now - 60);
    mapping snapshot = recurringMarketSnapshot("buy-price", order, 100000,
        0, now + 3600);

    mapping result = processRecurringOrder(snapshot, now);
    ExpectTrue(result["changed"]);
    ExpectEq(0, RecurringMarketAccess->querySettlementCount(),
        "A buy above its explicit marginal price limit must not settle");
    ExpectSubStringMatch("buy limit",
        snapshot["trader"]["company"]["recurring local market orders"]
            ["buy-price"]["last result"]);
    ExpectEq(10, RecurringMarketPort->getLocalMarketStock(recurringOak));

    order = recurringMarketOrder("buy", 1, "all-or-nothing",
        reference["last unit price"], reference["total"] - 1, 0,
        now - 60);
    snapshot = recurringMarketSnapshot("buy-cap", order, 100000, 0,
        now + 3600);
    result = processRecurringOrder(snapshot, now);
    ExpectEq(0, RecurringMarketAccess->querySettlementCount(),
        "A buy above its cumulative spend cap must not settle");
    ExpectSubStringMatch("spend cap",
        snapshot["trader"]["company"]["recurring local market orders"]
            ["buy-cap"]["last result"]);
}

/////////////////////////////////////////////////////////////////////////////
void RecurringMarketBlockRetriesWithoutBackfillingMissedCadence()
{
    int now = time();
    setupRecurringMarket(10, 10, 1000000);
    mapping reference = RecurringMarketPort->previewLocalMarketOrder(
        recurringOak, 1, "buy");
    mapping order = recurringMarketOrder("buy", 1, "all-or-nothing",
        reference["last unit price"] - 1, 1000000, 0, now - 60);
    mapping snapshot = recurringMarketSnapshot("retry-cadence", order,
        100000, 0, now + 3600);

    mapping blocked = processRecurringOrder(snapshot, now);
    mapping savedOrder = snapshot["trader"]["company"]
        ["recurring local market orders"]["retry-cadence"];
    ExpectEq(1, blocked["processed"]);
    ExpectEq(now + order["cadence"], savedOrder["next execution"]);
    ExpectSubStringMatch("buy limit", savedOrder["last result"]);
    ExpectEq(0, RecurringMarketAccess->querySettlementCount());

    mapping early = processRecurringOrder(snapshot, now + 3599);
    ExpectEq(0, early["processed"],
        "A blocked order waits until its next scheduled cadence");
    ExpectEq(0, RecurringMarketAccess->querySettlementCount());

    savedOrder["unit price limit"] = reference["last unit price"];
    int recoveryTime = now + 10 * order["cadence"];
    snapshot["trader"]["company"]["warehouses"][order["port"]]
        ["rent paid"] = recoveryTime + 3600;
    mapping recovered = processRecurringOrder(snapshot, recoveryTime);
    savedOrder = snapshot["trader"]["company"]
        ["recurring local market orders"]["retry-cadence"];
    ExpectEq(1, recovered["processed"]);
    ExpectEq(1, RecurringMarketAccess->querySettlementCount(),
        "A late recovery executes once instead of backfilling missed runs");
    ExpectEq(recoveryTime + order["cadence"],
        savedOrder["next execution"]);
    ExpectSubStringMatch("Filled 1 units", savedOrder["last result"]);
}

/////////////////////////////////////////////////////////////////////////////
void RecurringSaleHonorsPriceFloorAndWarehouseReserve()
{
    int now = time();
    setupRecurringMarket(0, 10, 1000000);
    mapping reference = RecurringMarketPort->previewLocalMarketOrder(
        recurringOak, 1, "sell");
    mapping order = recurringMarketOrder("sell", 3, "allow-partial",
        reference["last unit price"], 0, 5, now - 60);
    mapping snapshot = recurringMarketSnapshot("sell-partial", order, 0,
        6, now + 3600);

    mapping result = processRecurringOrder(snapshot, now);
    mapping savedOrder = snapshot["trader"]["company"]
        ["recurring local market orders"]["sell-partial"];
    ExpectEq(1, result["processed"]);
    ExpectEq(1, RecurringMarketAccess->querySettlementCount());
    ExpectEq(5, snapshot["trader"]["company"]["warehouses"]
        [order["port"]]["inventory"][recurringOak],
        "Allow-partial may sell only the unit above the reserve");
    ExpectEq(1, RecurringMarketPort->getLocalMarketStock(recurringOak));
    ExpectSubStringMatch("Filled 1 units", savedOrder["last result"]);

    setupRecurringMarket(0, 10, 1000000);
    reference = RecurringMarketPort->previewLocalMarketOrder(recurringOak,
        1, "sell");
    order = recurringMarketOrder("sell", 1, "all-or-nothing",
        reference["last unit price"] + 1, 0, 0, now - 60);
    snapshot = recurringMarketSnapshot("sell-price", order, 0, 2,
        now + 3600);
    result = processRecurringOrder(snapshot, now);
    ExpectEq(0, RecurringMarketAccess->querySettlementCount(),
        "A sell below its explicit unit-price floor must remain blocked");
    ExpectEq(2, snapshot["trader"]["company"]["warehouses"]
        [order["port"]]["inventory"][recurringOak]);
    ExpectSubStringMatch("sell limit",
        snapshot["trader"]["company"]["recurring local market orders"]
            ["sell-price"]["last result"]);
}

/////////////////////////////////////////////////////////////////////////////
void RecurringAllOrNothingAndAllowPartialPoliciesAreDistinct()
{
    int now = time();
    setupRecurringMarket(1, 10, 1000000);
    mapping reference = RecurringMarketPort->previewLocalMarketOrder(
        recurringOak, 1, "buy");
    mapping order = recurringMarketOrder("buy", 2, "all-or-nothing",
        reference["last unit price"] * 2, 1000000, 0, now - 60);
    mapping snapshot = recurringMarketSnapshot("buy-whole", order, 100000,
        0, now + 3600);

    processRecurringOrder(snapshot, now);
    ExpectEq(0, RecurringMarketAccess->querySettlementCount(),
        "All-or-nothing must not fill a quantity larger than stock");
    ExpectEq(1, RecurringMarketPort->getLocalMarketStock(recurringOak));

    order = recurringMarketOrder("buy", 2, "allow-partial",
        reference["last unit price"] * 2, 1000000, 0, now - 60);
    snapshot = recurringMarketSnapshot("buy-partial", order, 100000, 0,
        now + 3600);
    processRecurringOrder(snapshot, now);
    ExpectEq(1, RecurringMarketAccess->querySettlementCount());
    ExpectEq(1, snapshot["trader"]["company"]["warehouses"]
        [order["port"]]["inventory"][recurringOak]);
    ExpectEq(0, RecurringMarketPort->getLocalMarketStock(recurringOak));
}

/////////////////////////////////////////////////////////////////////////////
void RecurringMarketExecutionsAreBoundedPerOwnerAndPass()
{
    int now = time();
    setupRecurringMarket(10, 10, 1000000);
    mapping snapshot = recurringMarketSnapshot("seed", ([
        "port": RecurringMarketPort->getPortName(),
        "commodity": recurringOak,
        "action": "buy",
        "quantity": 1,
        "cadence": 3600,
        "next execution": now - 60,
        "unit price limit": 100000,
        "total spend cap": 1000000,
        "spent": 0,
        "reserve stock": 0,
        "partial policy": "all-or-nothing",
        "status": "active",
        "last result": "Waiting."
    ]), 1000000, 0, now + 3600);
    mapping company = snapshot["trader"]["company"];
    mapping orders = ([]);
    for (int index = 0; index < 10; index++)
    {
        string orderId = sprintf("order-%02d", index);
        orders[orderId] = recurringMarketOrder("buy", 1,
            "all-or-nothing", 100000, 1000000, 0, now - 60);
    }
    company["recurring local market orders"] = orders;

    mapping result = processRecurringOrder(snapshot, now);
    ExpectEq(8, result["processed"]);
    ExpectEq(8, RecurringMarketAccess->querySettlementCount());
    ExpectTrue(orders["order-08"]["next execution"] <= now,
        "Orders beyond the per-pass cap remain due for a later pass");
}

/////////////////////////////////////////////////////////////////////////////
void RecurringOrdersPauseWhenTheWarehouseLeaseExpires()
{
    int now = time();
    setupRecurringMarket(5, 10, 1000000);
    mapping reference = RecurringMarketPort->previewLocalMarketOrder(
        recurringOak, 1, "buy");
    mapping order = recurringMarketOrder("buy", 1, "all-or-nothing",
        reference["last unit price"] * 2, 1000000, 0, now - 60);
    mapping snapshot = recurringMarketSnapshot("expired-lease", order,
        100000, 0, now - 1);

    mapping result = processRecurringOrder(snapshot, now);
    mapping savedOrder = snapshot["trader"]["company"]
        ["recurring local market orders"]["expired-lease"];
    ExpectTrue(result["changed"]);
    ExpectEq("paused", savedOrder["status"]);
    ExpectSubStringMatch("lease has expired", savedOrder["last result"]);
    ExpectEq(0, RecurringMarketAccess->querySettlementCount());
    ExpectEq(5, RecurringMarketPort->getLocalMarketStock(recurringOak));
}

/////////////////////////////////////////////////////////////////////////////
void RecurringMarketReceiptReplayDoesNotSettleTwice()
{
    int now = time();
    setupRecurringMarket(5, 10, 1000000);
    mapping quote = RecurringMarketPort->previewLocalMarketOrder(
        recurringOak, 1, "buy");
    mapping order = recurringMarketOrder("buy", 1, "all-or-nothing",
        quote["last unit price"], 1000000, 0, now - 60);
    mapping snapshot = recurringMarketSnapshot("buy-replay", order, 100000,
        0, now + 3600);

    mapping first = processRecurringOrder(snapshot, now);
    mapping savedOrder = snapshot["trader"]["company"]
        ["recurring local market orders"]["buy-replay"];
    string operationId = savedOrder["last operation id"];
    int stockAfterFirst = RecurringMarketPort->getLocalMarketStock(
        recurringOak);
    int cashAfterFirst = snapshot["trader"]["company"]["cash"];

    mapping duplicate = RecurringMarketAccess->
        settleRecurringLocalMarketOrderForDueWork(snapshot,
            order["port"], recurringOak, operationId, "buy", 1,
            quote["total"], quote["revision"], quote["stock"],
            quote["budget"], quote["target"], quote["stock"] - 1,
            quote["budget"] + quote["total"]);

    ExpectEq(1, RecurringMarketAccess->querySettlementCount());
    ExpectEq(1, duplicate["settled"]);
    ExpectEq(stockAfterFirst,
        RecurringMarketPort->getLocalMarketStock(recurringOak));
    ExpectEq(cashAfterFirst, snapshot["trader"]["company"]["cash"]);
    ExpectEq(1, first["atomic committed"]);
    ExpectEq(1, snapshot["runtime domain revision"],
        "Settlement and the owner runtime snapshot advance together");
}

/////////////////////////////////////////////////////////////////////////////
void DueVehicleComponentRecoveryIsPersistedAndReplaySafe()
{
    mapping snapshot = pendingVehicleComponentSnapshot(time() - 1);
    mapping first = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    mapping replay = getService("dueWork")->processDueWorkSnapshotForTesting(
        first["data"], getService("environment")->worldMinute());
    mapping repeated = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    object vehicle = restoreVehicleRecordForTest(
        first["data"]["trader"]["vehicles"][0]);

    ExpectTrue(first["success"]);
    ExpectTrue(first["changed"]);
    ExpectEq(1, first["processed"]);
    ExpectEq("wagon cargo bed", vehicle->getComponents()["cargo1"]);
    ExpectEq("oak",
        vehicle->getComponentMaterials("cargo1")["wood"]);
    ExpectEq(0, sizeof(vehicle->query("pending construction")));
    ExpectTrue(replay["success"]);
    ExpectFalse(replay["changed"]);
    ExpectEq(0, replay["processed"]);
    ExpectEq(first["data"]["trader"]["vehicles"][0]["item data"],
        replay["data"]["trader"]["vehicles"][0]["item data"]);
    ExpectEq(1, sizeof(repeated["data"]["trader"]["vehicles"]));
    ExpectEq(first["data"]["trader"]["vehicles"][0]["item data"],
        repeated["data"]["trader"]["vehicles"][0]["item data"]);
    destruct(vehicle);
}

/////////////////////////////////////////////////////////////////////////////
void NotDueVehicleComponentRecoveryPreservesSavedRecord()
{
    mapping snapshot = pendingVehicleComponentSnapshot(time() + 60);
    string originalData =
        snapshot["trader"]["vehicles"][0]["item data"];
    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    object vehicle = restoreVehicleRecordForTest(
        result["data"]["trader"]["vehicles"][0]);

    ExpectTrue(result["success"]);
    ExpectFalse(result["changed"]);
    ExpectEq(originalData,
        result["data"]["trader"]["vehicles"][0]["item data"]);
    ExpectTrue(member(vehicle->query("pending construction"),
        "cargo1"));
    ExpectEq("unbuilt cargo", vehicle->getComponents()["cargo1"]);
    destruct(vehicle);
}

/////////////////////////////////////////////////////////////////////////////
void VehicleComponentRecoveryIsBoundedPerOwner()
{
    for (int index = 0; index < 9; index++)
    {
        object vehicle = Player->addVehicle("wagon",
            "eledhel trading post");
        vehicle->initializeVehicle(
            getService("vehicle")->queryVehicleBlueprint("wagon"));
        vehicle->set("pending construction", ([
            "cargo1": ([
                "component": "wagon cargo bed",
                "construction completion": time() - 1
            ]),
            "cargo2": ([
                "component": "wagon cargo bed",
                "construction completion": time() - 1
            ])
        ]));
    }

    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(playerSnapshot(),
            getService("environment")->worldMinute());
    int pendingComponents = 0;
    foreach (mapping record in result["data"]["trader"]["vehicles"])
    {
        object vehicle = restoreVehicleRecordForTest(record);
        pendingComponents +=
            sizeof(vehicle->query("pending construction"));
        destruct(vehicle);
    }

    ExpectTrue(result["success"]);
    ExpectEq(16, result["processed"]);
    ExpectEq(2, pendingComponents);
}

/////////////////////////////////////////////////////////////////////////////
void InvalidDueVehicleComponentDoesNotCommitPartialSnapshot()
{
    mapping snapshot = pendingVehicleComponentSnapshot(time() - 1);
    object vehicle = restoreVehicleRecordForTest(
        snapshot["trader"]["vehicles"][0]);
    mapping pending = vehicle->query("pending construction");
    pending["cargo2"] = pending["cargo1"] + ([]);
    pending["cargo1"]["component"] = "nonexistent component";
    vehicle->set("pending construction", pending);
    snapshot["trader"]["vehicles"][0]["item data"] = vehicle->query("all");
    destruct(vehicle);
    string originalData = snapshot["trader"]["vehicles"][0]["item data"];
    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectFalse(result["success"]);
    ExpectEq(originalData,
        snapshot["trader"]["vehicles"][0]["item data"]);
    ExpectEq(originalData,
        result["data"]["trader"]["vehicles"][0]["item data"]);
    ExpectEq(0, result["processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void InvalidVehicleSnapshotIsReportedWithoutMutation()
{
    mapping snapshot = playerSnapshot();
    snapshot["trader"]["vehicles"] = ({ ([ "id": "invalid-vehicle" ]) });
    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectFalse(result["success"]);
    ExpectTrue(sizeof(result["error"]) > 0);
    ExpectEq("invalid-vehicle",
        snapshot["trader"]["vehicles"][0]["id"]);
    ExpectEq(0, result["processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void GlobalMarketSchedulePassIsBounded()
{
    string *items = ({});
    for (int item = 0; item < 65; item++)
    {
        items += ({ sprintf("commodity-%d", item) });
    }
    SchedulePort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    SchedulePort->setScheduledMarketItemsForTest(items);

    int processed = getService("dueWork")->
        processLocalMarketSchedulesForTesting(({ SchedulePort }), time());

    ExpectEq(64, processed,
        "A global pass processes no more than its configured market limit");
    int advanced = 0;
    foreach (string commodity in items)
    {
        advanced += SchedulePort->scheduledMarketAdvancesForTest(commodity);
    }
    ExpectEq(processed, advanced,
        "The pass advances exactly the scheduled markets it reports");
}

/////////////////////////////////////////////////////////////////////////////
void DomainProductionUsesFiniteStockCapacityAndBoundedCatchup()
{
    object service = getService("dueWork");
    int now = time();
    mapping facility = ([
        "last processed": now - 20 * 3600,
        "cycle seconds": 3600,
        "source remaining": 5,
        "stock": 0,
        "capacity": 24,
        "output per cycle": 2
    ]);
    mapping site = ([
        "last processed": now - 20 * 3600,
        "source remaining": 100,
        "quantity per hour": 3,
        "stock": 0,
        "capacity": 100
    ]);

    ExpectEq(5, service->processDomainFacilityWorkOrder(facility, now, 1));
    ExpectEq(0, facility["source remaining"]);
    ExpectEq(10, facility["stock"]);
    ExpectFalse(service->domainFacilityWorkOrderHasBacklog(facility, now, 1));
    ExpectFalse(service->domainFacilityWorkOrderHasBacklog(facility, now, 0));
    ExpectEq(0, service->processDomainFacilityWorkOrder(facility, now, 1));

    ExpectEq(24, service->processDomainResourceSiteWorkOrder(site, now, 1));
    ExpectEq(8 * 3600, site["last processed"] - (now - 20 * 3600));
    ExpectEq(76, site["source remaining"]);
    ExpectEq(24, site["stock"]);
    ExpectTrue(service->domainResourceSiteWorkOrderHasBacklog(
        site, now, 1));
    ExpectFalse(service->domainResourceSiteWorkOrderHasBacklog(
        site, now, 0));
}

/////////////////////////////////////////////////////////////////////////////
void WeeklyResourceSiteProductionWaitsForItsConfiguredCycle()
{
    object service = getService("dueWork");
    int now = time();
    mapping site = ([
        "last processed": now - (RESOURCE_SITE_WEEK_SECONDS - 1),
        "source remaining": 4,
        "output per cycle": 1,
        "cycle seconds": RESOURCE_SITE_WEEK_SECONDS,
        "stock": 0,
        "capacity": 2
    ]);

    ExpectEq(0, service->processDomainResourceSiteWorkOrder(site, now, 1));
    ExpectFalse(service->domainResourceSiteWorkOrderHasBacklog(
        site, now, 1));

    site["last processed"] = now - RESOURCE_SITE_WEEK_SECONDS;
    ExpectTrue(service->domainResourceSiteWorkOrderHasBacklog(site, now, 1));
    ExpectEq(1, service->processDomainResourceSiteWorkOrder(site, now, 1));
    ExpectEq(3, site["source remaining"]);
    ExpectEq(1, site["stock"]);
    ExpectEq(RESOURCE_SITE_WEEK_SECONDS,
        site["last processed"] - (now - RESOURCE_SITE_WEEK_SECONDS));
}

/////////////////////////////////////////////////////////////////////////////
void PausedResourceSiteProductionDoesNotAccrueOrBackfill()
{
    object service = getService("dueWork");
    object calendar = getService("environment");
    int now = time();
    mapping site = ([
        "paused": 1,
        "last processed": now - 20 * RESOURCE_SITE_WEEK_SECONDS,
        "last processed world minute": calendar->worldMinute() - 100,
        "seasonal cycle progress": 321,
        "seasons": ({ "winter" }),
        "source remaining": 40,
        "output per cycle": 1,
        "cycle seconds": RESOURCE_SITE_WEEK_SECONDS,
        "stock": 0,
        "capacity": 20
    ]);
    int lastProcessed = site["last processed"];
    int lastWorldMinute = site["last processed world minute"];

    ExpectEq(0, service->processDomainResourceSiteWorkOrder(site, now, 1));
    ExpectEq(0, site["stock"]);
    ExpectEq(40, site["source remaining"]);
    ExpectEq(lastProcessed, site["last processed"]);
    ExpectEq(lastWorldMinute, site["last processed world minute"]);
    ExpectEq(321, site["seasonal cycle progress"]);
    ExpectFalse(service->domainResourceSiteWorkOrderHasBacklog(
        site, now, 1),
        "A paused order cannot schedule offline catch-up");
}

/////////////////////////////////////////////////////////////////////////////
void PausedMiningCompanyProductionDoesNotAccrueOrBackfill()
{
    object service = getService("dueWork");
    int now = time();
    mapping workOrder = ([
        "paused": 1,
        "last processed": now - 20 * 3600,
        "cycle seconds": 3600,
        "source remaining": 40,
        "output per cycle": 2,
        "stock": 0,
        "capacity": 24
    ]);
    int lastProcessed = workOrder["last processed"];

    ExpectEq(0, service->processDomainFacilityWorkOrder(workOrder, now, 1));
    ExpectEq(0, workOrder["stock"]);
    ExpectEq(40, workOrder["source remaining"]);
    ExpectEq(lastProcessed, workOrder["last processed"]);
    ExpectFalse(service->domainFacilityWorkOrderHasBacklog(
        workOrder, now, 1),
        "A paused mining-company order cannot schedule catch-up");
}

/////////////////////////////////////////////////////////////////////////////
void PausedOfflineMiningCompanyProductionReplaysWithoutOutput()
{
    Player->seedDomainUpgradeForTest("eledhel trading post", "trading",
        "mining company");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object service = getService("dueWork");
    service->reconcileDomainProductionForPlayer(Player, 0);

    object miner = Player->addHenchman("eledhel trading post", ([
        "name": "Paused Offline Mine Worker",
        "type": "miner",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Paused Offline Mine Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object domainService = getService("domain");
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", miner->rosterId()));
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", foreman->rosterId()));
    ExpectTrue(Player->setDomainFacilityProductionTimeForTest(
        "eledhel trading post", time() - 20 * 3600));

    mapping snapshot = playerSnapshot();
    mapping workOrder = snapshot["holdings"]["eledhel trading post"]
        ["facility work orders"]["mining company"];
    workOrder["paused"] = 1;
    int lastProcessed = workOrder["last processed"];
    int initialStock = workOrder["stock"];
    int initialReserve = workOrder["source remaining"];
    mapping first = service->processDueWorkSnapshotForTesting(snapshot,
        getService("environment")->worldMinute());
    mapping replay = service->processDueWorkSnapshotForTesting(first["data"],
        getService("environment")->worldMinute());
    mapping firstOrder = first["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    mapping replayOrder = replay["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];

    ExpectTrue(first["success"]);
    ExpectEq(0, first["processed"]);
    ExpectEq(initialStock, firstOrder["stock"]);
    ExpectEq(initialReserve, firstOrder["source remaining"]);
    ExpectEq(lastProcessed, firstOrder["last processed"]);
    ExpectTrue(replay["success"]);
    ExpectEq(0, replay["processed"]);
    ExpectEq(firstOrder["stock"], replayOrder["stock"]);
    ExpectEq(firstOrder["source remaining"], replayOrder["source remaining"]);
    ExpectEq(firstOrder["last processed"], replayOrder["last processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void PausedOfflineResourceSiteWorkOrderReplaysWithoutProduction()
{
    string siteIdentity =
        "/areas/test-resource-sites/region.c|2x5|test-coppice|test-wood";
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object forester = Player->addHenchman("eledhel trading post", ([
        "name": "Paused Offline Coppice Worker",
        "type": "forester",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Paused Offline Coppice Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    Player->seedDomainResourceSiteWorkOrderForTest("eledhel trading post",
        siteIdentity, resourceSiteOrder(siteIdentity, 50, 50));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "eledhel trading post", siteIdentity,
        forester->rosterId()));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "eledhel trading post", siteIdentity,
        foreman->rosterId()));
    Player->setDomainResourceSiteProductionTimeForTest(
        "eledhel trading post", siteIdentity, time() - 20 * 3600);

    mapping snapshot = playerSnapshot();
    mapping order = snapshot["holdings"]["eledhel trading post"]
        ["resource site work orders"][siteIdentity];
    order["paused"] = 1;
    int lastProcessed = order["last processed"];
    mapping first = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    mapping replay = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    mapping firstOrder = first["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];
    mapping replayOrder = replay["data"]["holdings"]
        ["eledhel trading post"]["resource site work orders"][siteIdentity];

    ExpectEq(0, firstOrder["stock"]);
    ExpectEq(50, firstOrder["source remaining"]);
    ExpectEq(lastProcessed, firstOrder["last processed"]);
    ExpectEq(firstOrder["stock"], replayOrder["stock"]);
    ExpectEq(firstOrder["source remaining"], replayOrder["source remaining"]);
    ExpectEq(firstOrder["last processed"], replayOrder["last processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void SeasonalResourceSiteProductionExcludesOffSeasonAndKeepsProgress()
{
    object service = getService("dueWork");
    object calendar = getService("environment");
    int originalYear = calendar->currentYear();
    int originalDay = calendar->currentDay();
    int expectedProgress = 0;
    int previousWorldMinute = 0;
    int currentWorldMinute = 0;
    int secondsPerWorldMinute = calendar->worldMinuteIntervalSeconds();
    calendar->setYear(100);
    calendar->setDay(182);

    mapping site = ([
        "last processed": time(),
        "last processed world minute": calendar->worldMinute(),
        "seasonal cycle progress": 0,
        "seasons": ({ "summer" }),
        "source remaining": 10,
        "output per cycle": 1,
        "cycle seconds": 15000,
        "stock": 0,
        "capacity": 10
    ]);

    previousWorldMinute = site["last processed world minute"];
    calendar->setDay(183);
    currentWorldMinute = calendar->worldMinute();
    expectedProgress += calendar->seasonalMinutesBetween(
        previousWorldMinute, currentWorldMinute, site["seasons"]) *
        secondsPerWorldMinute;
    ExpectEq(0, service->processDomainResourceSiteWorkOrder(
        site, time(), 1));
    ExpectEq(expectedProgress, site["seasonal cycle progress"]);

    previousWorldMinute = site["last processed world minute"];
    calendar->setYear(101);
    calendar->setDay(92);
    currentWorldMinute = calendar->worldMinute();
    expectedProgress += calendar->seasonalMinutesBetween(
        previousWorldMinute, currentWorldMinute, site["seasons"]) *
        secondsPerWorldMinute;
    ExpectEq(0, service->processDomainResourceSiteWorkOrder(
        site, time(), 1));
    ExpectEq(expectedProgress, site["seasonal cycle progress"],
        "Autumn, winter, and spring do not contribute to summer work");

    previousWorldMinute = site["last processed world minute"];
    calendar->setDay(93);
    currentWorldMinute = calendar->worldMinute();
    expectedProgress += calendar->seasonalMinutesBetween(
        previousWorldMinute, currentWorldMinute, site["seasons"]) *
        secondsPerWorldMinute;
    ExpectEq(0, service->processDomainResourceSiteWorkOrder(
        site, time(), 1));
    ExpectEq(expectedProgress, site["seasonal cycle progress"]);

    previousWorldMinute = site["last processed world minute"];
    calendar->setDay(94);
    currentWorldMinute = calendar->worldMinute();
    expectedProgress += calendar->seasonalMinutesBetween(
        previousWorldMinute, currentWorldMinute, site["seasons"]) *
        secondsPerWorldMinute;
    int expectedProduction = expectedProgress / 15000;
    expectedProgress -= expectedProduction * 15000;
    ExpectEq(1, expectedProduction);
    ExpectEq(expectedProduction, service->processDomainResourceSiteWorkOrder(
        site, time(), 1));
    ExpectEq(1, site["stock"]);
    ExpectEq(expectedProgress, site["seasonal cycle progress"]);

    calendar->setDay(182);
    mapping cappedSite = ([
        "last processed": time(),
        "last processed world minute": calendar->worldMinute(),
        "seasonal cycle progress": 0,
        "seasons": ({ "summer" }),
        "source remaining": 50,
        "output per cycle": 1,
        "cycle seconds": 60,
        "stock": 0,
        "capacity": 50
    ]);
    calendar->setDay(183);
    ExpectEq(8, service->processDomainResourceSiteWorkOrder(
        cappedSite, time(), 1));
    ExpectEq(8, cappedSite["stock"]);
    ExpectTrue(service->domainResourceSiteWorkOrderHasBacklog(
        cappedSite, time(), 1));

    calendar->setYear(originalYear);
    calendar->setDay(originalDay);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineMiningCompanyProductionIsBoundedCappedAndReplaySafe()
{
    Player->seedDomainUpgradeForTest("eledhel trading post", "trading",
        "mining company");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    object service = getService("dueWork");
    service->reconcileDomainProductionForPlayer(Player, 0);

    object miner = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Mine Worker",
        "type": "miner",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Mine Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    Player->getDomainHoldingsForService()["eledhel trading post"]
        ["upgrades"]["trading"]["condition"] = 0;
    object domainService = getService("domain");
    ExpectFalse(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", miner->rosterId()),
        "A zero-condition mine cannot accept workers");
    Player->getDomainHoldingsForService()["eledhel trading post"]
        ["upgrades"]["trading"]["condition"] = 100;
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", miner->rosterId()));
    ExpectTrue(domainService->assignHenchmanToFacilityWorkOrderForPlayer(
        Player, "eledhel trading post", foreman->rosterId()));

    int now = time();
    ExpectTrue(Player->setDomainFacilityProductionTimeForTest(
        "eledhel trading post", now - 20 * 3600));
    mapping snapshot = playerSnapshot();
    mapping first = service->processDueWorkSnapshotForTesting(snapshot,
        getService("environment")->worldMinute());
    mapping replay = service->processDueWorkSnapshotForTesting(first["data"],
        getService("environment")->worldMinute());
    mapping firstOrder = first["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    mapping replayOrder = replay["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];

    ExpectTrue(first["success"]);
    ExpectEq(8, first["processed"],
        "Offline production catches up at most eight cycles per pass");
    ExpectEq(16, firstOrder["stock"]);
    ExpectEq(4, firstOrder["source remaining"]);
    ExpectTrue(replay["success"]);
    ExpectEq(4, replay["processed"],
        "A later pass advances only the remaining due production");
    ExpectEq(24, replayOrder["stock"]);
    ExpectEq(0, replayOrder["source remaining"]);

    mapping completedReplay = service->processDueWorkSnapshotForTesting(
        replay["data"], getService("environment")->worldMinute());
    mapping completedOrder = completedReplay["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    ExpectTrue(completedReplay["success"]);
    ExpectFalse(completedReplay["changed"]);
    ExpectEq(0, completedReplay["processed"]);
    ExpectEq(replayOrder["stock"], completedOrder["stock"],
        "Replaying completed production does not duplicate output");

    mapping cappedSnapshot = deep_copy(snapshot);
    mapping cappedOrder = cappedSnapshot["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    cappedOrder["stock"] = 20;
    mapping capped = service->processDueWorkSnapshotForTesting(
        cappedSnapshot, getService("environment")->worldMinute());
    mapping cappedResult = capped["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];

    ExpectTrue(capped["success"]);
    ExpectEq(2, capped["processed"]);
    ExpectEq(24, cappedResult["stock"],
        "Offline production never exceeds the facility stock capacity");
    ExpectEq(10, cappedResult["source remaining"]);

    mapping damagedSnapshot = deep_copy(snapshot);
    mapping damagedFacility = damagedSnapshot["holdings"]
        ["eledhel trading post"]["upgrades"]["trading"];
    damagedFacility["condition"] = 0;
    int disabledAt = time();
    mapping disabled = service->processDueWorkSnapshotForTesting(
        damagedSnapshot, disabledAt);
    mapping disabledOrder = disabled["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    ExpectTrue(disabled["success"]);
    ExpectEq(0, disabled["processed"],
        "A zero-condition mine produces no resources");
    ExpectTrue(disabledOrder["last processed"] >= disabledAt,
        "Disabled production does not accrue catch-up time");

    disabled["data"]["holdings"]["eledhel trading post"]["upgrades"]
        ["trading"]["condition"] = 100;
    mapping resumed = service->processDueWorkSnapshotForTesting(
        disabled["data"], getService("environment")->worldMinute());
    mapping resumedOrder = resumed["data"]["holdings"]
        ["eledhel trading post"]["facility work orders"]["mining company"];
    ExpectTrue(resumed["success"]);
    ExpectEq(0, resumed["processed"],
        "Production resumes from the repair time without disabled backlog");
    ExpectEq(0, resumedOrder["stock"]);

    Player->getDomainHoldingsForService()["eledhel trading post"]
        ["upgrades"]["trading"]["condition"] = 0;
    ExpectEq(0, service->reconcileDomainProductionForPlayer(Player, 0),
        "Online reconciliation also disables a damaged mine");
    mapping liveOrder = Player->getDomainHoldingsForService()
        ["eledhel trading post"]["facility work orders"]["mining company"];
    ExpectEq(0, liveOrder["stock"]);
    Player->getDomainHoldingsForService()["eledhel trading post"]
        ["upgrades"]["trading"]["condition"] = 100;
    ExpectEq(0, service->reconcileDomainProductionForPlayer(Player, 0),
        "Repair does not backfill production from the disabled interval");
    ExpectEq(0, liveOrder["stock"]);
}

/////////////////////////////////////////////////////////////////////////////
void MiningCompanyWorkOrderInitializationIsIdempotent()
{
    int completedAt = time() - 60;
    mapping holding = ([
        "upgrades": ([
            "mine": ([
                "name": "mining company",
                "construction completion": completedAt
            ])
        ])
    ]);
    mapping holdings = ([ "eledhel trading post": holding ]);
    object service = getService("dueWork");

    ExpectEq(1, service->initializeDomainFacilityWorkOrders(holdings,
        time()));
    mapping workOrder =
        holding["facility work orders"]["mining company"];
    ExpectEq(completedAt, workOrder["last processed"]);
    ExpectEq(12, workOrder["source remaining"]);
    ExpectEq(24, workOrder["capacity"]);
    ExpectEq(0, service->initializeDomainFacilityWorkOrders(holdings,
        time()));
    ExpectEq(completedAt,
        holding["facility work orders"]["mining company"]["last processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void DueAndNotDueTravelWorkIsDistinguished()
{
    int worldMinute = getService("environment")->worldMinute();
    mapping snapshot = departedJourney(worldMinute + 20);
    mapping notDue = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, worldMinute);

    ExpectTrue(notDue["success"]);
    ExpectFalse(notDue["changed"]);
    ExpectEq("departed",
        notDue["data"]["trader"]["company"]["journey"]["status"]);

    destruct(Player);
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("duework%d%d", time(), random(1000000000)));
    Player->addPlayerHolding("eledhel trading post");
    Player->initializeTrader();
    Player->setCurrentLocation("Eledhel");
    snapshot = departedJourney(worldMinute);
    mapping due = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, worldMinute);

    ExpectTrue(due["success"]);
    ExpectTrue(due["changed"]);
    ExpectEq("ready",
        due["data"]["trader"]["company"]["journey"]["status"]);
    ExpectEq("journey-ready:" +
        due["data"]["trader"]["company"]["journey"]["request id"],
        due["data"]["trader"]["company"]["journey"]
            ["arrival ready receipt"]);
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDomainProjectCompletionReleasesSavedWorkersOnce()
{
    object worker = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Construction Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string element = "storehouse";
    string reference = "eledhel trading post:" + element + ":offline";
    worker->assignDuty("pending project", reference);

    mapping snapshot = playerSnapshot();
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        ([ element: ([
            "construction started": time() - 600,
            "construction completion": time() - 1,
            "assignment reference": reference,
            "assigned workers": ([
                "stonemason": ([
                    worker->rosterId(): ([
                        "worker id": worker->rosterId()
                    ])
                ])
            ])
        ]) ]);

    mapping first = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    mapping replay = getService("dueWork")->
        processDueWorkSnapshotForTesting(first["data"],
            getService("environment")->worldMinute());
    Recovered = clone_object("/lib/tests/support/services/mockPlayer.c");
    Recovered->addPlayerHolding("eledhel trading post");
    Recovered->restoreDomainsForTest(first["data"]);

    ExpectTrue(first["success"]);
    ExpectTrue(first["changed"]);
    ExpectEq(1, first["processed"]);
    ExpectFalse(member(first["data"]["holdings"]
        ["eledhel trading post"]["pending projects"], element));
    ExpectTrue(member(first["data"]["holdings"]
        ["eledhel trading post"]["upgrades"], element));
    ExpectEq("idle",
        Recovered->getHenchmanById(worker->rosterId())->activity());
    ExpectEq("pending project", worker->activity());
    ExpectTrue(replay["success"]);
    ExpectFalse(replay["changed"]);
    ExpectEq(0, replay["processed"]);
}

/////////////////////////////////////////////////////////////////////////////
void NotDueDomainProjectRemainsPendingOffline()
{
    mapping snapshot = playerSnapshot();
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        ([ "storehouse": ([
            "construction started": time(),
            "construction completion": time() + 60
        ]) ]);

    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectTrue(result["success"]);
    ExpectFalse(result["changed"]);
    ExpectEq(0, result["processed"]);
    ExpectTrue(member(result["data"]["holdings"]
        ["eledhel trading post"]["pending projects"], "storehouse"));
    ExpectFalse(member(result["data"]["holdings"]
        ["eledhel trading post"]["upgrades"], "storehouse"));
}

/////////////////////////////////////////////////////////////////////////////
void InvalidSavedProjectWorkerPreventsOfflinePromotion()
{
    object worker = Player->addHenchman("eledhel trading post", ([
        "name": "Reserved Construction Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    worker->assignDuty("vehicle crew", "another operation");

    mapping snapshot = playerSnapshot();
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        ([ "storehouse": ([
            "construction started": time() - 600,
            "construction completion": time() - 1,
            "assignment reference": "project:offline",
            "assigned workers": ([
                "stonemason": ([
                    worker->rosterId(): ([
                        "worker id": worker->rosterId()
                    ])
                ])
            ])
        ]) ]);

    mapping interrupted = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectFalse(interrupted["success"]);
    ExpectTrue(member(interrupted["data"]["holdings"]
        ["eledhel trading post"]["pending projects"], "storehouse"));
    ExpectFalse(member(interrupted["data"]["holdings"]
        ["eledhel trading post"]["upgrades"], "storehouse"));
    ExpectEq("vehicle crew", worker->activity());
}

/////////////////////////////////////////////////////////////////////////////
void OfflineDomainProjectCompletionIsBoundedPerOwner()
{
    mapping snapshot = playerSnapshot();
    mapping projects = ([]);
    for (int index = 0; index < 33; index++)
    {
        string element = sprintf("project-%02d", index);
        projects[element] = ([
            "construction started": time() - 600,
            "construction completion": time() - 1
        ]);
    }
    snapshot["holdings"]["eledhel trading post"]["pending projects"] =
        projects;

    mapping result = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectTrue(result["success"]);
    ExpectEq(32, result["processed"]);
    ExpectEq(1, sizeof(result["data"]["holdings"]
        ["eledhel trading post"]["pending projects"]));
}

/////////////////////////////////////////////////////////////////////////////
void HullCompletionStagesDeliveryAndWorkerReleaseIdempotently()
{
    object worker = Player->addHenchman("eledhel trading post", ([
        "name": "Offline Hull Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string requestId = "offline-hull-retry";
    string reference = "hull construction:" + requestId;
    worker->assignDuty("hull construction", reference);

    mapping snapshot = playerSnapshot();
    snapshot["trader"]["company"]["hull projects"][requestId] = ([
        "request id": requestId,
        "blueprint": "handcart",
        "location": "eledhel trading post",
        "status": "in progress",
        "construction started": time() - 600,
        "construction completion": time() - 1,
        "assignment reference": reference,
        "assigned workers": ([
            "carpenter": ({ worker->rosterId() })
        ])
    ]);

    mapping first = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    mapping retry = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectTrue(first["success"]);
    ExpectEq("complete",
        first["data"]["trader"]["company"]["hull projects"][requestId]
            ["status"]);
    ExpectEq("hull-complete:" + requestId,
        first["data"]["trader"]["company"]["hull projects"][requestId]
            ["completion receipt"]);
    ExpectEq(1, sizeof(first["data"]["trader"]["vehicles"]));
    ExpectEq(first["data"]["trader"]["vehicles"][0]["id"],
        retry["data"]["trader"]["company"]["hull completion receipts"]
            ["hull-complete:" + requestId]);

    Recovered = clone_object("/lib/tests/support/services/mockPlayer.c");
    Recovered->addPlayerHolding("eledhel trading post");
    Recovered->restoreDomainsForTest(first["data"]);
    Recovered->restoreTraderForTest(([
        "trader": first["data"]["trader"]
    ]));
    ExpectEq("idle",
        Recovered->getHenchmanById(worker->rosterId())->activity());
    ExpectEq(1, sizeof(Recovered->getVehiclesAtLocation(
        "eledhel trading post")));
}

/////////////////////////////////////////////////////////////////////////////
void InvalidReservationDoesNotPartiallyDeliverHull()
{
    object worker = Player->addHenchman("eledhel trading post", ([
        "name": "Reserved Hull Carpenter",
        "type": "carpenter",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    string requestId = "offline-hull-interrupted";
    worker->assignDuty("vehicle crew", "another operation");

    mapping snapshot = playerSnapshot();
    snapshot["trader"]["company"]["hull projects"][requestId] = ([
        "request id": requestId,
        "blueprint": "handcart",
        "location": "eledhel trading post",
        "status": "in progress",
        "construction started": time() - 600,
        "construction completion": time() - 1,
        "assignment reference": "hull construction:" + requestId,
        "assigned workers": ([
            "carpenter": ({ worker->rosterId() })
        ])
    ]);

    mapping interrupted = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());

    ExpectFalse(interrupted["success"]);
    ExpectEq("in progress",
        interrupted["data"]["trader"]["company"]["hull projects"][requestId]
            ["status"]);
    ExpectEq(0, sizeof(interrupted["data"]["trader"]["vehicles"]));
    ExpectEq("vehicle crew", worker->activity());
}

/////////////////////////////////////////////////////////////////////////////
void ReadyJourneyUsesNormalAuthoredMovementAfterRestore()
{
    string anchor = "";
    OriginPort = load_object(
        "/lib/modules/domains/trading/ports/eledhel.c");
    DestinationPort = load_object(
        "/lib/modules/domains/trading/ports/ethyl-tirath.c");
    anchor = DestinationPort->getPortAnchor();
    move_object(Player, OriginPort);

    object vehicle = Player->addVehicle("caravel", "Eledhel");
    vehicle->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("caravel"));
    mapping routeInfo = ([
        "type": "maritime",
        "days": 0,
        "danger": 0,
        "destination anchor": anchor
    ]);
    string requestId = sprintf("due-reconnect-%d-%d", time(),
        random(1000000000));
    ExpectTrue(getService("travel")->beginJourney(Player, requestId,
        "Eledhel",
        "Ethyl-Tirath", routeInfo, 0, vehicle, ([])));

    mapping snapshot = playerSnapshot();
    mapping due = getService("dueWork")->
        processDueWorkSnapshotForTesting(snapshot,
            getService("environment")->worldMinute());
    ExpectTrue(due["success"]);
    ExpectEq("ready",
        due["data"]["trader"]["company"]["journey"]["status"]);

    Player->restoreTraderForTest(([
        "trader": due["data"]["trader"]
    ]));
    Player->addCommands();
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    Selector->setPendingJourney(
        getService("travel")->getPendingJourney(Player));
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
    Selector->initiateSelector(Player);
    command("1", Player);

    ExpectEq(DestinationPort, environment(Player));
    ExpectEq("Ethyl-Tirath", Player->getCurrentLocation());
    ExpectEq(0, sizeof(getService("travel")->getPendingJourney(Player)));
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    if (objectp(Recovered))
    {
        destruct(Recovered);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(SchedulePort))
    {
        destruct(SchedulePort);
    }
    if (objectp(RecurringMarketPort))
    {
        destruct(RecurringMarketPort);
    }
    if (objectp(RecurringMarketAccess))
    {
        destruct(RecurringMarketAccess);
    }
}

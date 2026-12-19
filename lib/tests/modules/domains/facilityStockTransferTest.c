//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
private object Database;

private string IronOre =
    "/lib/instances/items/materials/metal-ores/iron.c";
private string AshWood =
    "/lib/instances/items/materials/wood/ash.c";

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "completeDomainStorehouse",
        "setDomainStorehouseInventory" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database->PrepDatabase();
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("stock-owner");
    Player->addResearchTree(
        "/lib/instances/research/domains/domainStewardship.c");
    Player->initiateResearch(
        "/lib/instances/research/domains/tasks/basicTasks.c");
    Player.addPlayerHolding("argalach castle");
    Player.skipDomainSnapshotSaveForTest(1);
    Player->initializeTrader();
    Player->addCash(2000);
    Player.seedDomainUpgradeForTest("argalach castle", "trading",
        "mining company");
    getService("dueWork")->reconcileDomainProductionForPlayer(Player, 0);
    Player.setDomainFacilityStockForTest("argalach castle", 8);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Player);
    destruct(Database);
}

/////////////////////////////////////////////////////////////////////////////
private void completeDomainStorehouse()
{
    mapping holding =
        Player->getDomainHoldingsForService()["argalach castle"];
    if (!mappingp(holding["upgrades"]))
    {
        holding["upgrades"] = ([]);
    }
    holding["upgrades"]["storage northwest castle building"] = ([
        "name": "Storehouse",
        "construction completion": time(),
        "selected sections": ([
            "storage floorplan": ([ "selection": "warehouse" ])
        ])
    ]);
}

/////////////////////////////////////////////////////////////////////////////
private void setDomainStorehouseInventory(mapping inventory)
{
    mapping holding =
        Player->getDomainHoldingsForService()["argalach castle"];
    holding["storehouse"] = ([ "inventory": inventory ]);
}

void StockManagementWorkflowsBelongToTheDomainService()
{
    object service = getService("domain");
    ExpectFalse(function_exists("configureDomainFacilityPort", Player));
    ExpectFalse(function_exists("transferDomainFacilityStockToPort",
        Player));
    ExpectTrue(function_exists("configureDomainFacilityPortForPlayer",
        service));
    ExpectTrue(function_exists(
        "transferDomainFacilityStockToPortForPlayer", service));
    ExpectTrue(function_exists(
        "transferDomainFacilityStockToStorehouseForPlayer", service));
}

void TransfersOnlyOwnedStockToAnExplicitlyLinkedAuthorizedWarehouse()
{
    object service = getService("domain");
    mapping before = Player->getDomainFacilityStock("argalach castle");
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"),
        "Reading an absent warehouse must not create it");
    Player->getWarehouse("Eledhel");
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"),
        "Reading an absent warehouse must not create it");
    ExpectFalse(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel"),
        "A missing warehouse cannot be linked");
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"));

    ExpectFalse(getService("warehouse")->storeInWarehouse(Player, IronOre, 2,
        "Eledhel"),
        "A transfer attempt cannot create an unleased warehouse");
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"));
    ExpectFalse(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", IronOre, 2, "before-link"),
        "Stock cannot move before the holding-to-port link is configured");
    ExpectFalse(service->transferDomainFacilityStockToPortForPlayer(Player,
        "hillgarath trading post", IronOre, 2, "unowned-holding"),
        "A player cannot transfer stock from an unowned holding");
    ExpectFalse(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Unknown Port"));
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Unknown Port"));

    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"),
        "Eledhel storage lease should be saved");
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, IronOre, 2,
        "Eledhel"), "Initial Eledhel stock should be stored");
    ExpectTrue(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel"),
        "A leased warehouse should be linkable");
    ExpectTrue(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", IronOre, 3, "mine-to-eledhel-1"),
        "Linked facility stock should transfer into the lease");

    mapping stock = Player->getDomainFacilityStock("argalach castle");
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(before["stock"] - 3, stock["stock"]);
    ExpectEq(5, warehouse["inventory"][IronOre]);
}

/////////////////////////////////////////////////////////////////////////////
void TransferRejectsUnanchoredAdurinAndNonExactCommodityIds()
{
    object service = getService("domain");
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Adurin"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, IronOre, 1,
        "Adurin"));
    ExpectFalse(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Adurin"),
        "Unanchored ports cannot authorize a logistics handoff");
    ExpectFalse(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", "metal", 1, "category-not-commodity"));

    mapping stock = Player->getDomainFacilityStock("argalach castle");
    mapping warehouse = Player->getWarehouse("Adurin");
    ExpectEq(8, stock["stock"]);
    ExpectEq(1, warehouse["inventory"][IronOre]);
}

/////////////////////////////////////////////////////////////////////////////
void ExpiredPortLeaseBlocksFacilityConfigurationAndTransfers()
{
    object service = getService("domain");
    object warehouseService = getService("warehouse");
    ExpectTrue(warehouseService->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(warehouseService->storeInWarehouse(Player, IronOre, 2,
        "Eledhel"));
    ExpectTrue(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    warehouse["rent paid"] = time() - 1;
    ExpectTrue(Player->setWarehouseState("Eledhel", warehouse));

    ExpectFalse(warehouseService->getWarehouseLeaseStatus(Player,
        "Eledhel")["active"]);
    ExpectFalse(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel"));
    ExpectFalse(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", IronOre, 3, "expired-port-lease"));
    ExpectEq(8,
        Player->getDomainFacilityStock("argalach castle")["stock"]);
    ExpectEq(2,
        Player->getWarehouse("Eledhel")["inventory"][IronOre]);
}

/////////////////////////////////////////////////////////////////////////////
void ExpiredWarehouseIsNotOfferedByTheFacilityStockSelector()
{
    object warehouseService = getService("warehouse");
    object domainService = getService("domain");
    ExpectTrue(warehouseService->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(domainService->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    warehouse["rent paid"] = time() - 1;
    ExpectTrue(Player->setWarehouseState("Eledhel", warehouse));

    object selector = clone_object(
        "/lib/modules/domains/facilityStockSelector.c");
    selector->setLocation("argalach castle");
    move_object(selector, Player);
    selector->initiateSelector(Player);
    selector->applySelection("2");

    string menu = selector->displayMessage();
    ExpectSubStringMatch("No authorized port warehouses", menu);
    ExpectEq(0, sizeof(regexp(({ menu }), "Eledhel")));
    destruct(selector);
}

/////////////////////////////////////////////////////////////////////////////
void TransferEnforcesWarehouseCapacity()
{
    object service = getService("domain");
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, IronOre,
        10000, "Eledhel"));
    ExpectTrue(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel"));

    ExpectFalse(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", IronOre, 1, "full-warehouse"));
    ExpectEq(8,
        Player->getDomainFacilityStock("argalach castle")["stock"]);
    ExpectEq(10000,
        Player->getWarehouse("Eledhel")["inventory"][IronOre]);
}

/////////////////////////////////////////////////////////////////////////////
void TransferRequestIsReplaySafeAndSaveFailureRestoresBothLedgers()
{
    object service = getService("domain");
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, IronOre, 2,
        "Eledhel"));
    ExpectTrue(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel"));

    Player.failDomainSnapshotSaveForTest(1);
    ExpectFalse(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", IronOre, 3, "retryable-transfer"));
    mapping stock = Player->getDomainFacilityStock("argalach castle");
    mapping workOrder =
        Player->getDomainFacilityWorkOrder("argalach castle");
    ExpectEq(8, stock["stock"]);
    ExpectEq(2,
        Player->getWarehouse("Eledhel")["inventory"][IronOre]);
    ExpectFalse(member(mappingp(workOrder["stock transfer receipts"]) ?
        workOrder["stock transfer receipts"] : ([]), "retryable-transfer"));

    Player.failDomainSnapshotSaveForTest(0);
    ExpectTrue(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", IronOre, 3, "retryable-transfer"));
    ExpectTrue(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", IronOre, 3, "retryable-transfer"),
        "A replay with the same receipt must not transfer twice");
    ExpectFalse(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", IronOre, 4, "retryable-transfer"),
        "A receipt cannot be replayed with different terms");
    stock = Player->getDomainFacilityStock("argalach castle");
    ExpectEq(5, stock["stock"]);
    ExpectEq(5,
        Player->getWarehouse("Eledhel")["inventory"][IronOre]);
}

/////////////////////////////////////////////////////////////////////////////
void CapturedSiteTransfersItsExactCommodityToAnExistingPortWarehouse()
{
    object service = getService("domain");
    string siteIdentity =
        "/areas/test-resource-sites/region.c|1x4|ash-coppice|ash-wood";
    Player->seedDomainResourceSiteWorkOrderForTest("argalach castle",
        siteIdentity, ([
            "version": 1,
            "site identity": siteIdentity,
            "resource id": "ash-wood",
            "resource name": "ash",
            "product": AshWood,
            "worker role": "forester",
            "source total": 96,
            "source remaining": 60,
            "quantity per hour": 3,
            "output per cycle": 1,
            "cycle seconds": 3600,
            "stock": 12,
            "capacity": 24,
            "last processed": time(),
            "seasons": ({ "winter" }),
            "last processed world minute":
                getService("environment")->worldMinute() - 120,
            "seasonal cycle progress": 1800,
            "assigned workers": ([ "forester": 0, "foreman": 0 ])
        ]));
    object forester = Player->addHenchman("argalach castle", ([
        "name": "Transfer Test Forester",
        "type": "forester",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman("argalach castle", ([
        "name": "Transfer Test Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "argalach castle", siteIdentity, forester->rosterId()));
    ExpectTrue(getService("domain")->assignHenchmanToResourceSiteForPlayer(
        Player, "argalach castle", siteIdentity, foreman->rosterId()));
    mapping preparedOrder = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity);
    preparedOrder["stock"] = 24;
    preparedOrder["last processed world minute"] =
        getService("environment")->worldMinute() - 120;
    preparedOrder["seasonal cycle progress"] = 1800;
    Player->seedDomainResourceSiteWorkOrderForTest("argalach castle",
        siteIdentity, preparedOrder);
    completeDomainStorehouse();
    int originalWorldMinute = preparedOrder["last processed world minute"];
    int storehouseTransferStarted = time();
    Player.failDomainSnapshotSaveForTest(1);
    ExpectFalse(service->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", AshWood, 5, "ash-site-storehouse-failure",
        siteIdentity));
    mapping failedStorehouseOrder = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity);
    ExpectEq(originalWorldMinute,
        failedStorehouseOrder["last processed world minute"]);
    ExpectEq(1800, failedStorehouseOrder["seasonal cycle progress"]);
    Player.failDomainSnapshotSaveForTest(0);
    ExpectTrue(service->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", AshWood, 5, "ash-site-storehouse",
        siteIdentity));
    mapping storehouseOrder = Player->getDomainResourceSiteWorkOrder(
        "argalach castle", siteIdentity);
    ExpectEq(19, storehouseOrder["stock"]);
    ExpectTrue(storehouseOrder["last processed"] >=
        storehouseTransferStarted,
        "Storehouse transfers restart the resource production clock");
    ExpectEq(getService("environment")->worldMinute(),
        storehouseOrder["last processed world minute"]);
    ExpectEq(0, storehouseOrder["seasonal cycle progress"]);
    ExpectEq(5, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][AshWood]);
    Player->setDomainResourceSiteProductionTimeForTest("argalach castle",
        siteIdentity, time() - 20 * 3600);

    ExpectFalse(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel", siteIdentity),
        "A capture site cannot create a missing port warehouse");
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, IronOre, 1,
        "Eledhel"));
    ExpectTrue(service->configureDomainFacilityPortForPlayer(Player,
        "argalach castle", "Eledhel", siteIdentity));
    ExpectFalse(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", "wood", 2, "wrong-resource-category",
        siteIdentity));
    int transferStarted = time();
    ExpectTrue(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", AshWood, 4, "ash-site-transfer", siteIdentity));
    ExpectTrue(service->transferDomainFacilityStockToPortForPlayer(Player,
        "argalach castle", AshWood, 4, "ash-site-transfer", siteIdentity),
        "A site transfer receipt is replay-safe");

    mapping order = Player->getDomainResourceSiteWorkOrder("argalach castle",
        siteIdentity);
    ExpectTrue(order["last processed"] >= transferStarted,
        "Transferring stock restarts production from the transfer time");
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(15, order["stock"],
        "Port transfer starts a fresh production interval");
    ExpectEq(4, warehouse["inventory"][AshWood]);
    ExpectEq(1, warehouse["inventory"][IronOre]);

    mapping domains = Player->snapshotDomainsForTest();
    mapping trader = Player->snapshotTraderForTest();
    mapping snapshot = ([
        "holdings": domains["holdings"],
        "henchmen": domains["henchmen"],
        "trader": trader["trader"],
        "runtime domain revision": 0
    ]);
    mapping due = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    ExpectTrue(due["success"]);
    ExpectEq(15, due["data"]["holdings"]["argalach castle"]
        ["resource site work orders"][siteIdentity]["stock"],
        "A port transfer does not immediately backfill production");
}

/////////////////////////////////////////////////////////////////////////////
void QuarryProductionCanBeTransferredToAnExistingPortWarehouse()
{
    object service = getService("domain");
    object region = clone_object("/areas/minlach/surrounding/region.c");
    object room = region->getEnvironment("3x5");
    mapping site = room->getCapturableHarvestSite("granite");
    string siteIdentity = site["site identity"];
    string product = site["product"];
    string location = "argalach castle";
    mapping order = ([
        "version": 1,
        "site identity": siteIdentity,
        "site key": site["site key"],
        "resource id": site["resource id"],
        "resource name": site["resource name"],
        "region identity": site["region identity"],
        "coordinates": site["coordinates"],
        "product": product,
        "worker role": site["worker role"],
        "source total": site["reserve"],
        "source remaining": site["reserve"],
        "output per cycle": site["output per cycle"],
        "cycle seconds": site["cycle seconds"],
        "stock": 0,
        "capacity": site["capacity"],
        "last processed": time() - 20 * 3600,
        "tool requirement configured":
            site["tool requirement configured"],
        "required equipment": site["required equipment"],
        "assigned workers": ([ "stonemason": 0, "foreman": 0 ])
    ]);
    Player->seedDomainResourceSiteWorkOrderForTest(location, siteIdentity,
        order);
    object mason = Player->addHenchman(location, ([
        "name": "Granite Transfer Mason",
        "type": "stonemason",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object foreman = Player->addHenchman(location, ([
        "name": "Granite Transfer Foreman",
        "type": "foreman",
        "persona": "swordsman",
        "level": 5,
        "activity": "idle"
    ]));
    object pickaxe = clone_object(
        "/lib/instances/items/weapons/hammers/pick-axe.c");
    move_object(pickaxe, Player);
    ExpectTrue(service->assignHenchmanToResourceSiteForPlayer(Player,
        location, siteIdentity, mason->rosterId()));
    ExpectTrue(service->assignHenchmanToResourceSiteForPlayer(Player,
        location, siteIdentity, foreman->rosterId()));
    ExpectTrue(service->provisionHenchmanForResourceSiteForPlayer(Player,
        location, siteIdentity, mason->rosterId()));
    Player->setDomainResourceSiteProductionTimeForTest(location, siteIdentity,
        time() - 20 * 3600);

    mapping domains = Player->snapshotDomainsForTest();
    mapping trader = Player->snapshotTraderForTest();
    mapping snapshot = ([
        "holdings": domains["holdings"],
        "henchmen": domains["henchmen"],
        "trader": trader["trader"],
        "runtime domain revision": 0
    ]);
    mapping due = getService("dueWork")->processDueWorkSnapshotForTesting(
        snapshot, getService("environment")->worldMinute());
    ExpectTrue(due["success"]);
    mapping producedOrder = due["data"]["holdings"][location]
        ["resource site work orders"][siteIdentity];
    ExpectEq(site["capacity"], producedOrder["stock"]);
    ExpectEq(site["reserve"] - site["capacity"],
        producedOrder["source remaining"]);

    Player->seedDomainResourceSiteWorkOrderForTest(location, siteIdentity,
        producedOrder);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, IronOre, 1,
        "Eledhel"));
    ExpectTrue(service->configureDomainFacilityPortForPlayer(Player, location,
        "Eledhel", siteIdentity));
    ExpectTrue(service->transferDomainFacilityStockToPortForPlayer(Player,
        location, product, 5, "granite-quarry-port-transfer", siteIdentity));
    ExpectTrue(service->transferDomainFacilityStockToPortForPlayer(Player,
        location, product, 5, "granite-quarry-port-transfer", siteIdentity),
        "Quarry transfer receipts are replay-safe");

    mapping transferredOrder =
        Player->getDomainResourceSiteWorkOrder(location, siteIdentity);
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(site["capacity"] - 5, transferredOrder["stock"]);
    ExpectEq(5, warehouse["inventory"][product]);
    ExpectEq(1, warehouse["inventory"][IronOre]);
    destruct(region);
}

/////////////////////////////////////////////////////////////////////////////
void TaskMenuProvidesReachableMiningStockManagement()
{
    object selector = clone_object("/lib/modules/domains/taskSelector.c");
    selector->setLocation("argalach castle");
    move_object(selector, Player);
    mapping menu = getService("domain")->getTaskMenu(Player,
        "argalach castle");
    string optionKey = 0;

    foreach (string key, mapping option in menu)
    {
        if (option["type"] == "facility stock")
        {
            optionKey = key;
        }
    }

    ExpectTrue(stringp(optionKey),
        "The holding task menu must expose mining company stock");
    selector->initiateSelector(Player);
    command(optionKey, Player);
    ExpectSubStringMatch("Mining company stock at argalach castle",
        implode(Player.caughtMessages(), "\n"));
    foreach (object item in all_inventory(Player))
    {
        if (program_name(item) ==
            "/lib/modules/domains/facilityStockSelector.c")
        {
            destruct(item);
        }
    }
    destruct(selector);
}

/////////////////////////////////////////////////////////////////////////////
void FacilityOutputCanBeReservedInTheStorehouseBeforePortTransfer()
{
    object service = getService("domain");
    completeDomainStorehouse();
    mapping workOrder =
        Player->getDomainFacilityWorkOrder("argalach castle");
    string product = workOrder["product"];

    ExpectTrue(service->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", product, 3, "mine-to-storehouse-1"));
    ExpectTrue(service->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", product, 3, "mine-to-storehouse-1"),
        "A repeated transfer receipt must not duplicate reserved stock");
    ExpectFalse(service->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", product, 4, "mine-to-storehouse-1"),
        "A transfer receipt is bound to the exact quantity");
    ExpectEq(5, Player->getDomainFacilityStock("argalach castle")["stock"]);
    ExpectEq(3, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][product]);

    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(service->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"));
    string portTransferId = sprintf("domain-storehouse-%d-%d", time(), 61);
    ExpectTrue(service->transferDomainStorehouseToPortForPlayer(Player,
        product, 2, "argalach castle", portTransferId));
    ExpectEq(1, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][product]);
    ExpectEq(2, Player->getWarehouse("Eledhel")["inventory"][product]);
}

/////////////////////////////////////////////////////////////////////////////
void FacilityStorehouseTransferRollsBackOnCapacityAndSaveFailure()
{
    object service = getService("domain");
    completeDomainStorehouse();
    mapping workOrder =
        Player->getDomainFacilityWorkOrder("argalach castle");
    string product = workOrder["product"];
    setDomainStorehouseInventory(([ product: 2500 ]));

    ExpectFalse(service->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", product, 1, "full-storehouse"));
    ExpectEq(8, Player->getDomainFacilityStock("argalach castle")["stock"]);

    setDomainStorehouseInventory(([]));
    Player->failDomainSnapshotSaveForTest(1);
    ExpectFalse(service->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", product, 2, "failed-storehouse-save"));
    ExpectEq(8, Player->getDomainFacilityStock("argalach castle")["stock"]);
    ExpectEq(0, sizeof(service->getDomainStorehouse(Player,
        "argalach castle")["inventory"]));

    Player->failDomainSnapshotSaveForTest(0);
    ExpectTrue(service->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", product, 2, "failed-storehouse-save"));
    ExpectEq(6, Player->getDomainFacilityStock("argalach castle")["stock"]);
    ExpectEq(2, service->getDomainStorehouse(Player,
        "argalach castle")["inventory"][product]);
}

/////////////////////////////////////////////////////////////////////////////
void FacilityStockSelectorOffersDomainStorehouseTransfer()
{
    object selector = clone_object(
        "/lib/modules/domains/facilityStockSelector.c");
    completeDomainStorehouse();
    selector->setLocation("argalach castle");
    move_object(selector, Player);
    selector->initiateSelector(Player);
    selector->applySelection("4");
    ExpectSubStringMatch("completed domain storehouse",
        selector->displayMessage());
    selector->applySelection("1");
    ExpectEq(7, Player->getDomainFacilityStock("argalach castle")["stock"]);
    mapping storehouse =
        getService("domain")->getDomainStorehouse(Player,
            "argalach castle");
    string product = Player->getDomainFacilityWorkOrder(
        "argalach castle")["product"];
    ExpectEq(1, storehouse["inventory"][product]);
    destruct(selector);
}

/////////////////////////////////////////////////////////////////////////////
void StorehouseOutputCanBeTransferredLoadedAndSoldAtAnotherPort()
{
    object domainService = getService("domain");
    object warehouseService = getService("warehouse");
    object tradingService = getService("trading");
    object travelService = getService("travel");
    object salePort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    mapping workOrder =
        Player->getDomainFacilityWorkOrder("argalach castle");
    string product = workOrder["product"];
    string portName = sprintf("Storehouse Haul Test %d",
        random(1000000000));
    completeDomainStorehouse();

    ExpectTrue(domainService->transferDomainFacilityStockToStorehouseForPlayer(
        Player, "argalach castle", product, 1, "storehouse-haul-output"),
        "Mining output should enter the completed domain storehouse");
    ExpectEq(1, domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"][product]);

    ExpectTrue(warehouseService->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(domainService->configureDomainStorehousePortForPlayer(Player,
        "argalach castle", "Eledhel"),
        "The leased authored port should be linkable");
    ExpectTrue(domainService->transferDomainStorehouseToPortForPlayer(Player,
        product, 1, "argalach castle",
        sprintf("domain-storehouse-%d-%d", time(),
            random(1000000000))),
        "Storehouse stock should transfer into its linked port warehouse");
    ExpectEq(0, domainService->getDomainStorehouse(Player,
        "argalach castle")["inventory"][product]);
    ExpectEq(1, Player->getWarehouse("Eledhel")["inventory"][product]);

    Player->setCurrentLocation("Eledhel");
    object ship = Player->addVehicle("picard", "Eledhel");
    ship->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("picard"));
    ExpectTrue(warehouseService->transferWarehouseToVehicle(Player, product,
        1, "Eledhel", ship),
        "Port stock should load into the local maritime vehicle");
    ExpectEq(0, Player->getWarehouse("Eledhel")["inventory"][product]);
    ExpectEq(1, ship->getCargoQuantity(product));

    salePort->setPortName(portName);
    salePort->configureLocalMarketItemWithBudget(product, 1.0, 0, 10, 0,
        1000000);
    tradingService->registerPort(salePort);
    mapping quote =
        tradingService->quoteLocalMarketOrder(salePort, product, 1, "sell");
    ExpectTrue(quote["valid"],
        "The destination market should quote the hauled commodity");
    int startingCash = tradingService->getTradingCash(Player);
    mapping routeInfo = ([
        "type": "maritime",
        "days": 0,
        "danger": 0
    ]);
    mapping policy = ([
        "item": product,
        "max batch": 1,
        "reserve floor": 0,
        "minimum sell price": quote["last unit price"],
        "allow partial fill": 1,
        "failure policy": "pause"
    ]);
    string journeyId = sprintf("storehouse-sale-%d",
        random(1000000000));
    ExpectTrue(travelService->beginHaulingJourney(Player, journeyId,
        "Eledhel", portName, routeInfo, 0, ship, ([]), policy),
        "The loaded vehicle should accept the bounded sale order");

    Player->setCurrentLocation(portName);
    ship->setLocation(portName);
    ExpectTrue(travelService->completeJourney(Player, journeyId, 1),
        "Arrival should settle the approved sale against the destination");
    ExpectEq(0, ship->getCargoQuantity(product));
    ExpectEq(1, salePort->getLocalMarketStock(product));
    ExpectTrue(tradingService->getTradingCash(Player) > startingCash);
    mapping journey = Player->getTravelJourneyState();
    ExpectEq("complete", journey["hauling order"]["status"]);

    destruct(salePort);
}

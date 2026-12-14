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
void Setup()
{
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database->PrepDatabase();
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("stock-owner");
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
            "stock": 12,
            "capacity": 24,
            "last processed": time(),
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
    Player->seedDomainResourceSiteWorkOrderForTest("argalach castle",
        siteIdentity, preparedOrder);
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
    ExpectEq(20, order["stock"]);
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
    ExpectEq(20, due["data"]["holdings"]["argalach castle"]
        ["resource site work orders"][siteIdentity]["stock"],
        "A full-stock interval cannot backfill after warehouse transfer");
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

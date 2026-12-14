//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object MockPort;
private object Database;

/////////////////////////////////////////////////////////////////////////////
private nomask varargs int depositPersonalInventory(object player,
    string itemBlueprint, mixed quantity, string location, string requestId)
{
    int ret = getService("warehouse")->transferPersonalInventoryToWarehouse(
        player, itemBlueprint, quantity, location, requestId);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private int loadTradeRunWarehouse(object player, string tradeRunId,
    string item, int quantity, string location)
{
    int ret = getService("warehouse")->loadFromWarehouseToVehicleForTradeRun(
        player, tradeRunId, item, quantity, location);
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "setupPlayerWithWarehouse",
        "depositPersonalInventory", "loadTradeRunWarehouse" });
}

/////////////////////////////////////////////////////////////////////////////
private void setupPlayerWithWarehouse()
{
    Player->initializeTrader();
    Player->addCash(5000);
    Player->setCurrentLocation("Eledhel");
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"),
        "Warehouse fixtures should lease storage explicitly");

    object barge = Player->addVehicle("barge", "Eledhel");
    if (objectp(barge))
    {
        object vehicleService = getService("vehicle");
        mapping blueprint =
            vehicleService->queryVehicleBlueprint("barge");
        barge->initializeVehicle(blueprint);
        barge->addCargo("grain", 5);
        barge->addCargo("wood", 3);
    }
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Database = clone_object("/lib/tests/modules/secure/fakeDatabase.c");
    Database->PrepDatabase();
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("warehousetest");
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");

    MockPort = clone_object(
        "/lib/tests/support/environment/mockTradePort.c");

    MockPort->setPortName("Eledhel");
    setupPlayerWithWarehouse();
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player)) { destruct(Player); }
    if (objectp(MockPort)) { destruct(MockPort); }
    if (objectp(Database)) { destruct(Database); }
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseInitializesWithDefaultCapacity()
{
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectTrue(mappingp(warehouse));
    ExpectEq(10000, warehouse["capacity"]);
    ExpectTrue(mappingp(warehouse["inventory"]));
}

/////////////////////////////////////////////////////////////////////////////
void NewWarehouseLeaseChargesFeeAndCreatesThirtyDayStorage()
{
    Player->removeWarehouseState("Eledhel");
    Player->addCash(200);
    int originalCash = Player->getCash();

    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    mapping leaseInfo = getService("warehouse")->getWarehouseLeaseStatus(
        Player, "Eledhel");
    mapping warehouse = Player->getWarehouse("Eledhel");

    ExpectTrue(leaseInfo["active"]);
    ExpectTrue(leaseInfo["expiry"] >= time() + 2591990);
    ExpectEq(originalCash - 100, Player->getCash());
    ExpectEq(10000, warehouse["capacity"]);
    ExpectEq(0, sizeof(warehouse["inventory"]));
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseRenewalExtendsFromCurrentExpiryAndKeepsGoods()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        3, "Eledhel"));
    mapping warehouse = Player->getWarehouseState("Eledhel");
    int priorExpiry = time() + 100000;
    warehouse["rent paid"] = priorExpiry;
    Player->setWarehouseState("Eledhel", warehouse);
    int originalCash = Player->getCash();

    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));

    warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(priorExpiry + 2592000, warehouse["rent paid"]);
    ExpectEq(3, warehouse["inventory"]["grain"]);
    ExpectEq(originalCash - 100, Player->getCash());
}

/////////////////////////////////////////////////////////////////////////////
void ExpiredWarehouseKeepsGoodsAndBlocksTransfersUntilRenewed()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        3, "Eledhel"));
    mapping warehouse = Player->getWarehouseState("Eledhel");
    warehouse["rent paid"] = time() - 1;
    Player->setWarehouseState("Eledhel", warehouse);

    mapping leaseInfo = getService("warehouse")->getWarehouseLeaseStatus(
        Player, "Eledhel");
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectFalse(leaseInfo["active"]);
    ExpectEq("expired", leaseInfo["status"]);
    ExpectFalse(getService("warehouse")->storeInWarehouse(Player, "grain",
        1, "Eledhel"));
    ExpectFalse(getService("warehouse")->transferWarehouseToVehicle(Player,
        "grain", 1, "Eledhel", vehicles[0]));
    ExpectEq(3, Player->getWarehouse("Eledhel")["inventory"]["grain"]);

    ExpectTrue(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(getService("warehouse")->transferWarehouseToVehicle(Player,
        "grain", 1, "Eledhel", vehicles[0]));
    ExpectEq(2, Player->getWarehouse("Eledhel")["inventory"]["grain"]);
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseReadAndFailedTransferDoNotCreateStorage()
{
    Player->removeWarehouseState("Eledhel");
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(0, warehouse["capacity"]);
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"));
    ExpectFalse(getService("warehouse")->storeInWarehouse(Player, "grain",
        1, "Eledhel"));
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);
    ExpectFalse(getService("warehouse")->transferVehicleToWarehouse(Player,
        "grain", 1, "Eledhel", vehicles[0]));
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"));
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseLeaseSaveFailureRollsBackFeeAndNewWarehouse()
{
    Player->removeWarehouseState("Eledhel");
    Player->addCash(200);
    int originalCash = Player->getCash();
    Player->failTradingStatePersistenceForTest(1);

    ExpectFalse(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));

    ExpectEq(originalCash, Player->getCash());
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Player,
        "Eledhel"));
    ExpectEq("not leased",
        getService("warehouse")->getWarehouseLeaseStatus(Player,
            "Eledhel")["status"]);
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseRenewalSaveFailureKeepsTheOriginalLeaseAndGoods()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        4, "Eledhel"));
    mapping warehouse = Player->getWarehouseState("Eledhel");
    int priorExpiry = time() + 50000;
    warehouse["rent paid"] = priorExpiry;
    Player->setWarehouseState("Eledhel", warehouse);
    int originalCash = Player->getCash();
    Player->failTradingStatePersistenceForTest(1);

    ExpectFalse(getService("warehouse")->leaseWarehouse(Player, "Eledhel"));

    warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(priorExpiry, warehouse["rent paid"]);
    ExpectEq(4, warehouse["inventory"]["grain"]);
    ExpectEq(originalCash, Player->getCash());
}

/////////////////////////////////////////////////////////////////////////////
void StoreInWarehouseAddsItems()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        10, "Eledhel"));
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(10, warehouse["inventory"]["grain"]);
}

/////////////////////////////////////////////////////////////////////////////
void StoreInWarehouseRejectsOverCapacity()
{
    ExpectFalse(
        getService("warehouse")->storeInWarehouse(Player, "grain", 20000,
            "Eledhel"),
        "Should reject storing beyond warehouse capacity");
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseAtDifferentLocationsAreIndependent()
{
    ExpectTrue(getService("warehouse")->leaseWarehouse(Player,
        "Hillgarath"));
    getService("warehouse")->storeInWarehouse(Player, "grain", 5,
        "Eledhel");
    getService("warehouse")->storeInWarehouse(Player, "wood", 3,
        "Hillgarath");

    mapping eledhelWh = Player->getWarehouse("Eledhel");
    mapping hillWh = Player->getWarehouse("Hillgarath");

    ExpectEq(5, eledhelWh["inventory"]["grain"]);
    ExpectFalse(member(eledhelWh["inventory"], "wood"),
        "Eledhel warehouse should not have wood");
    ExpectEq(3, hillWh["inventory"]["wood"]);
}

/////////////////////////////////////////////////////////////////////////////
void LoadFromWarehouseToVehicleTransfersCargo()
{
    getService("warehouse")->storeInWarehouse(Player, "grain", 10,
        "Eledhel");
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");

    ExpectTrue(sizeof(vehicles) > 0);
    int initialCargo = vehicles[0]->getCargoQuantity("grain");

    ExpectEq(5, initialCargo, "Vehicle should start with 5 grain cargo");

    ExpectTrue(getService("warehouse")->transferWarehouseToVehicle(
        Player, "grain", 5, "Eledhel", vehicles[0]),
        "Failed to load cargo from warehouse to vehicle");
    ExpectEq(initialCargo + 5,
        vehicles[0]->getCargoQuantity("grain"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(5, warehouse["inventory"]["grain"]);
}

/////////////////////////////////////////////////////////////////////////////
void UnloadFromVehicleToWarehouseTransfersCargo()
{
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);

    int initialGrain = vehicles[0]->getCargoQuantity("grain");
    ExpectTrue(initialGrain > 0);
    ExpectTrue(getService("warehouse")->transferVehicleToWarehouse(
        Player, "grain", 2, "Eledhel", vehicles[0]));
    ExpectEq(initialGrain - 2,
        vehicles[0]->getCargoQuantity("grain"));
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(2, warehouse["inventory"]["grain"]);
}

/////////////////////////////////////////////////////////////////////////////
void VehicleCargoCannotChangeDuringPendingJourney()
{
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    object barge = vehicles[0];
    mapping eventData = ([
        "type": "storm",
        "damage": 1,
        "loot": 0,
        "bribe cost": 0
    ]);

    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        4, "Eledhel"));
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "wood",
        4, "Eledhel"));
    ExpectTrue(Player->assignVehicleToTradeRun("journey-cargo", barge));
    ExpectTrue(getService("travel")->beginJourney(Player,
        "journey-cargo-lock",
        "Eledhel", "Hillgarath",
        ([ "type": "overland", "days": 1, "danger": 100 ]),
        50, barge, eventData));

    int initialGrain = barge->getCargoQuantity("grain");
    int initialWood = barge->getCargoQuantity("wood");
    ExpectFalse(getService("warehouse")->transferWarehouseToVehicle(Player,
        "grain", 1, "Eledhel", barge));
    ExpectFalse(getService("warehouse")->transferVehicleToWarehouse(Player,
        "wood", 1, "Eledhel", barge));
    ExpectFalse(loadTradeRunWarehouse(Player,
        "journey-cargo", "grain", 1, "Eledhel"));
    ExpectFalse(getService("warehouse")->
        unloadFromVehicleToWarehouseForTradeRun(Player, "journey-cargo",
            "wood", 1, "Eledhel"));
    ExpectFalse(Player->addCargoToVehicleForTradeRun(
        "journey-cargo", "grain", 1));
    ExpectFalse(Player->removeCargoFromVehicleForTradeRun(
        "journey-cargo", "wood", 1));

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(4, warehouse["inventory"]["grain"]);
    ExpectEq(4, warehouse["inventory"]["wood"]);
    ExpectEq(initialGrain, barge->getCargoQuantity("grain"));
    ExpectEq(initialWood, barge->getCargoQuantity("wood"));
}

/////////////////////////////////////////////////////////////////////////////
void AddTooMuchToVehicleFails()
{
    // Ensure warehouse has plenty of goods
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        100, "Eledhel"));

    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);

    string tradeRunId = "limit_run";
    ExpectTrue(Player->assignVehicleToTradeRun(tradeRunId, vehicles[0]));

    // barge initial grain is 5; capacity for barge is 20 -> free space = 15
    int initialCargo = vehicles[0]->getCargoQuantity("grain");
    ExpectEq(5, initialCargo, "Vehicle should start with 5 grain cargo");

    // Attempt to load more than free space (16 > 15)
    ExpectFalse(loadTradeRunWarehouse(Player,
        tradeRunId, "grain", 16, "Eledhel"),
        "Should not be able to load more than vehicle free space");

    // Ensure vehicle and warehouse unchanged
    ExpectEq(initialCargo, vehicles[0]->getCargoQuantity("grain"));
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(100, warehouse["inventory"]["grain"]);
}

/////////////////////////////////////////////////////////////////////////////
void LoadMoreThanWarehouseHasFails()
{
    // store 5 in the warehouse (reset)
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        5, "Eledhel"));

    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);

    string tradeRunId = "limit_run2";
    ExpectTrue(Player->assignVehicleToTradeRun(tradeRunId, vehicles[0]));

    // Attempt to load more than warehouse has should fail
    ExpectFalse(loadTradeRunWarehouse(Player,
        tradeRunId, "grain", 10, "Eledhel"),
        "Should not load more than warehouse inventory");

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(5, warehouse["inventory"]["grain"]);
}

/////////////////////////////////////////////////////////////////////////////
void UnloadMoreThanVehicleHasFails()
{
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);

    string tradeRunId = "limit_run3";
    ExpectTrue(Player->assignVehicleToTradeRun(tradeRunId, vehicles[0]));

    int vehicleGrain = vehicles[0]->getCargoQuantity("grain");
    // Attempt to unload more than vehicle has
    ExpectFalse(getService("warehouse")->
        unloadFromVehicleToWarehouseForTradeRun(Player, tradeRunId, "grain",
            vehicleGrain + 5, "Eledhel"),
        "Should not unload more than vehicle has");
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseSnapshotCannotMutateStoredInventory()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        10, "Eledhel"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    warehouse["inventory"]["grain"] = 1000;

    mapping currentWarehouse = Player->getWarehouse("Eledhel");
    ExpectEq(10, currentWarehouse["inventory"]["grain"]);
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseCapacityIncludesAllStoredItems()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        6000, "Eledhel"));

    ExpectFalse(getService("warehouse")->storeInWarehouse(Player, "wood",
        5000, "Eledhel"),
        "Different commodities must share the same warehouse capacity");

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(6000, warehouse["inventory"]["grain"]);
    ExpectFalse(member(warehouse["inventory"], "wood"));
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseRejectsInvalidItemsAndQuantities()
{
    ExpectFalse(getService("warehouse")->storeInWarehouse(Player, "grain",
        0, "Eledhel"));
    ExpectFalse(getService("warehouse")->storeInWarehouse(Player, "grain",
        -1, "Eledhel"));
    ExpectFalse(getService("warehouse")->storeInWarehouse(Player, "", 1,
        "Eledhel"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(0, sizeof(warehouse["inventory"]));
}

/////////////////////////////////////////////////////////////////////////////
void PersonalWarehouseTransfersPreserveExactStackQuantities()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    object oak = clone_object(oakPath);
    oak->set("quantity", 7);
    move_object(oak, Player);
    object secondOakStack = clone_object(oakPath);
    secondOakStack->set("quantity", 3);
    move_object(secondOakStack, Player);
    object warehouseService = getService("warehouse");
    mapping personalInventory =
        warehouseService->getPersonalWarehouseInventory(Player);

    ExpectFalse(depositPersonalInventory(Player, oakPath, 1.5,
        "Eledhel"));
    ExpectEq(10, personalInventory[oakPath]);
    ExpectEq(0, sizeof(Player->getWarehouse("Eledhel")["inventory"]));

    ExpectTrue(depositPersonalInventory(Player, oakPath, 8,
        "Eledhel"));
    personalInventory =
        warehouseService->getPersonalWarehouseInventory(Player);
    ExpectEq(2, personalInventory[oakPath]);
    ExpectEq(8, Player->getWarehouse("Eledhel")["inventory"][oakPath]);

    ExpectFalse(getService("warehouse")->transferWarehouseToPersonalInventory(
        Player, oakPath, 9, "Eledhel"));
    personalInventory =
        warehouseService->getPersonalWarehouseInventory(Player);
    ExpectEq(2, personalInventory[oakPath]);
    ExpectEq(8, Player->getWarehouse("Eledhel")["inventory"][oakPath]);

    ExpectTrue(getService("warehouse")->transferWarehouseToPersonalInventory(
        Player, oakPath, 2, "Eledhel"));
    personalInventory =
        warehouseService->getPersonalWarehouseInventory(Player);
    ExpectEq(4, personalInventory[oakPath]);
    ExpectEq(6, Player->getWarehouse("Eledhel")["inventory"][oakPath]);
}

/////////////////////////////////////////////////////////////////////////////
void PersonalWarehouseWithdrawalMergesIntoExistingStack()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    object oak = clone_object(oakPath);
    oak->set("quantity", 4);
    move_object(oak, Player);
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player,
        oakPath, 5, "Eledhel"));

    ExpectTrue(getService("warehouse")->transferWarehouseToPersonalInventory(
        Player, oakPath, 2, "Eledhel", "merge-withdrawal"));
    ExpectEq(6, oak->query("quantity"));
    ExpectEq(6, getService("warehouse")->
        getPersonalWarehouseInventory(Player)[oakPath]);
    ExpectEq(3, Player->getWarehouse("Eledhel")["inventory"][oakPath]);
}

/////////////////////////////////////////////////////////////////////////////
void PersonalWarehouseTransferRequestIdsPreventDuplicateMovement()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    string depositId = "warehouse-deposit-replay";
    string withdrawalId = "warehouse-withdrawal-replay";
    object oak = clone_object(oakPath);
    oak->set("quantity", 5);
    move_object(oak, Player);

    ExpectTrue(depositPersonalInventory(Player, oakPath, 2, "Eledhel",
        depositId));
    ExpectTrue(depositPersonalInventory(Player, oakPath, 2, "Eledhel",
        depositId));
    ExpectFalse(depositPersonalInventory(Player, oakPath, 1, "Eledhel",
        depositId));
    ExpectEq(3, oak->query("quantity"));
    ExpectEq(2,
        Player->getWarehouse("Eledhel")["inventory"][oakPath]);

    ExpectTrue(getService("warehouse")->
        transferWarehouseToPersonalInventory(Player, oakPath, 1, "Eledhel",
            withdrawalId));
    ExpectTrue(getService("warehouse")->
        transferWarehouseToPersonalInventory(Player, oakPath, 1, "Eledhel",
            withdrawalId));
    ExpectFalse(getService("warehouse")->
        transferWarehouseToPersonalInventory(Player, oakPath, 2, "Eledhel",
            withdrawalId));
    ExpectEq(1,
        Player->getWarehouse("Eledhel")["inventory"][oakPath]);
    ExpectEq(4, getService("warehouse")->
        getPersonalWarehouseInventory(Player)[oakPath]);
}

/////////////////////////////////////////////////////////////////////////////
void FailedPersonalWarehouseDepositRestoresInventoryAndWarehouse()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    object oak = clone_object(oakPath);
    oak->set("quantity", 5);
    move_object(oak, Player);
    Player->failPersonalWarehouseTransferPersistenceOnCallForTest(2);

    ExpectFalse(depositPersonalInventory(Player, oakPath, 2, "Eledhel",
        "failed-deposit"));
    ExpectEq(5, oak->query("quantity"));
    ExpectFalse(member(Player->getWarehouse("Eledhel")["inventory"],
        oakPath));
    ExpectFalse(sizeof(Player->
        getPersonalWarehouseTransferReceipt("failed-deposit")));
    ExpectEq("failed-deposit",
        Player->getPendingPersonalWarehouseTransfer()["request id"]);
    ExpectTrue(Player->personalWarehouseTransferNeedsReconnect());
    ExpectFalse(depositPersonalInventory(Player, oakPath, 1, "Eledhel"));
}

/////////////////////////////////////////////////////////////////////////////
void FailedPersonalWarehouseWithdrawalRestoresInventoryAndWarehouse()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    object oak = clone_object(oakPath);
    oak->set("quantity", 4);
    move_object(oak, Player);
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player,
        oakPath, 5, "Eledhel"));
    Player->failPersonalWarehouseTransferPersistenceOnCallForTest(2);

    ExpectFalse(getService("warehouse")->transferWarehouseToPersonalInventory(
        Player, oakPath, 2, "Eledhel", "failed-withdrawal"));
    ExpectEq(4, oak->query("quantity"));
    ExpectEq(4, getService("warehouse")->
        getPersonalWarehouseInventory(Player)[oakPath]);
    ExpectEq(5, Player->getWarehouse("Eledhel")["inventory"][oakPath]);
    ExpectFalse(sizeof(Player->
        getPersonalWarehouseTransferReceipt("failed-withdrawal")));
    ExpectEq("failed-withdrawal",
        Player->getPendingPersonalWarehouseTransfer()["request id"]);
    ExpectTrue(Player->personalWarehouseTransferNeedsReconnect());
    ExpectFalse(getService("warehouse")->transferWarehouseToPersonalInventory(
        Player, oakPath, 1, "Eledhel"));
    ExpectTrue(member(
        getService("warehouse")->getPersonalWarehouseInventory(Player),
        oakPath));
}

/////////////////////////////////////////////////////////////////////////////
void PersonalWarehouseRejectsNonTransferableCommodityStacks()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    object oak = clone_object(oakPath);
    oak->set("quantity", 3);
    oak->set("unique", 1);
    oak->set("no sell", 1);
    move_object(oak, Player);

    ExpectFalse(depositPersonalInventory(Player, oakPath, 2,
        "Eledhel"));
    ExpectEq(3, oak->query("quantity"));

    string torchPath = "/lib/environment/items/lighting/torch.c";
    object torch = clone_object(torchPath);
    move_object(torch, Player);
    ExpectFalse(depositPersonalInventory(Player, torchPath, 1,
        "Eledhel"));
    ExpectEq(0, sizeof(
        Player->getWarehouse("Eledhel")["inventory"]));
}

/////////////////////////////////////////////////////////////////////////////
void PersonalWarehouseDepositOverCapacityLeavesStackUntouched()
{
    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    object oak = clone_object(oakPath);
    oak->set("quantity", 5);
    move_object(oak, Player);
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player,
        "existing stock", 10000, "Eledhel"));

    ExpectFalse(depositPersonalInventory(Player, oakPath, 2,
        "Eledhel"));
    ExpectEq(5, oak->query("quantity"));
    ExpectEq(10000,
        Player->getWarehouse("Eledhel")["inventory"]["existing stock"]);
    ExpectFalse(member(Player->getWarehouse("Eledhel")["inventory"],
        oakPath));
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseTransferUsesTheExactItemKey()
{
    string itemPath = "/items/copper.c";
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, itemPath,
        3, "Eledhel"));

    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);
    ExpectTrue(Player->assignVehicleToTradeRun("exact_item", vehicles[0]));

    ExpectFalse(loadTradeRunWarehouse(Player,
        "exact_item", "copper", 1, "Eledhel"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(3, warehouse["inventory"][itemPath]);
    ExpectEq(0, vehicles[0]->getCargoQuantity("copper"));
}

/////////////////////////////////////////////////////////////////////////////
void LoadRejectsNonpositiveQuantityWithoutChangingEitherStore()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        5, "Eledhel"));

    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);
    ExpectTrue(Player->assignVehicleToTradeRun("invalid_load", vehicles[0]));
    int initialCargo = vehicles[0]->getCargoQuantity("grain");

    ExpectFalse(loadTradeRunWarehouse(Player,
        "invalid_load", "grain", 0, "Eledhel"));
    ExpectFalse(loadTradeRunWarehouse(Player,
        "invalid_load", "grain", -1, "Eledhel"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(5, warehouse["inventory"]["grain"]);
    ExpectEq(initialCargo, vehicles[0]->getCargoQuantity("grain"));
}

/////////////////////////////////////////////////////////////////////////////
void UnloadRejectsNonpositiveQuantityWithoutChangingEitherStore()
{
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);
    ExpectTrue(Player->assignVehicleToTradeRun("invalid_unload", vehicles[0]));
    int initialCargo = vehicles[0]->getCargoQuantity("grain");

    ExpectFalse(getService("warehouse")->
        unloadFromVehicleToWarehouseForTradeRun(Player, "invalid_unload",
            "grain", 0, "Eledhel"));
    ExpectFalse(getService("warehouse")->
        unloadFromVehicleToWarehouseForTradeRun(Player, "invalid_unload",
            "grain", -1, "Eledhel"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectFalse(member(warehouse["inventory"], "grain"));
    ExpectEq(initialCargo, vehicles[0]->getCargoQuantity("grain"));
}

/////////////////////////////////////////////////////////////////////////////
void TransferRejectsVehicleAwayFromTheSelectedPort()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        5, "Eledhel"));

    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);
    object vehicle = vehicles[0];
    vehicle->setLocation("Hillgarath");

    ExpectFalse(getService("warehouse")->transferWarehouseToVehicle(Player,
        "grain", 2, "Eledhel", vehicle));
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(5, warehouse["inventory"]["grain"]);
    ExpectEq(5, vehicle->getCargoQuantity("grain"));
}

/////////////////////////////////////////////////////////////////////////////
void TransferRejectsFractionalQuantitiesWithoutChangingEitherStore()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        5, "Eledhel"));
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);
    object vehicle = vehicles[0];
    int initialCargo = vehicle->getCargoQuantity("grain");

    ExpectFalse(getService("warehouse")->transferWarehouseToVehicle(Player,
        "grain", 1.5, "Eledhel", vehicle));
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(5, warehouse["inventory"]["grain"]);
    ExpectEq(initialCargo, vehicle->getCargoQuantity("grain"));
}

/////////////////////////////////////////////////////////////////////////////
void TransferRejectsVehicleNotOwnedByTrader()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        5, "Eledhel"));

    object vehicle = clone_object("/lib/items/vehicle.c");
    object vehicleService = getService("vehicle");
    vehicle->set("vehicle type", "barge");
    vehicle->setLocation("Eledhel");
    vehicle->initializeVehicle(
        vehicleService->queryVehicleBlueprint("barge"));

    ExpectFalse(getService("warehouse")->transferWarehouseToVehicle(Player,
        "grain", 1, "Eledhel", vehicle));
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(5, warehouse["inventory"]["grain"]);
    ExpectEq(0, vehicle->getCargoQuantity("grain"));
    destruct(vehicle);
}

/////////////////////////////////////////////////////////////////////////////
void UnloadRejectsWarehouseOverCapacityWithoutChangingEitherStore()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "wood",
        10000, "Eledhel"));
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);
    object vehicle = vehicles[0];
    int initialCargo = vehicle->getCargoQuantity("grain");

    ExpectFalse(getService("warehouse")->transferVehicleToWarehouse(Player,
        "grain", 1, "Eledhel", vehicle));
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(10000, warehouse["inventory"]["wood"]);
    ExpectFalse(member(warehouse["inventory"], "grain"));
    ExpectEq(initialCargo, vehicle->getCargoQuantity("grain"));
}

/////////////////////////////////////////////////////////////////////////////
void FailedVehicleInsertionDoesNotPartiallyTransferStock()
{
    ExpectTrue(getService("warehouse")->storeInWarehouse(Player, "grain",
        5, "Eledhel"));
    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0);
    object vehicle = vehicles[0];
    int initialCargo = vehicle->getCargoQuantity("grain");
    Player->failWarehouseCargoInsertionForTest(1);

    ExpectFalse(getService("warehouse")->transferWarehouseToVehicle(Player,
        "grain", 2, "Eledhel", vehicle));
    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(5, warehouse["inventory"]["grain"]);
    ExpectEq(initialCargo, vehicle->getCargoQuantity("grain"));
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Trader;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Trader = clone_object("/lib/modules/trader.c");
    Trader->initializeTrader();
    Trader->addVehicle("wagon", "eledhel");
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Trader);
}

/////////////////////////////////////////////////////////////////////////////
void DefaultValuesAreCorrect()
{
    ExpectEq("Unnamed Trading Company", Trader->getFirmName());
    ExpectEq(0, Trader->getCash());
    ExpectEq(0, Trader->getBank());
    ExpectEq(0, Trader->getDebt());
    ExpectEq("", Trader->getCurrentLocation());
    object *vehicles = Trader->getVehicles();
    ExpectEq(1, sizeof(vehicles));
    ExpectEq("wagon", vehicles[0]->query("vehicle type"));
    ExpectEq("eledhel", vehicles[0]->getLocation());
}

/////////////////////////////////////////////////////////////////////////////
void TraderPersistenceWorkflowsLiveInService()
{
    object persistence = getService("traderPersistence");

    ExpectTrue(function_exists("serializeTrader", persistence));
    ExpectTrue(function_exists("loadTrader", persistence));
    ExpectFalse(function_exists("destroyRestoredTraderVehicles", Trader));
    ExpectFalse(function_exists("restoreTraderSnapshot", Trader));
}

/////////////////////////////////////////////////////////////////////////////
void RecurringMarketOrdersHaveBackwardCompatibleDefaultsAndValidation()
{
    object persistence = clone_object("/lib/realizations/player.c");
    object traderPersistence = getService("traderPersistence");
    object trader = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    trader->Name("recurring-order-persistence-test");
    trader->initializeTrader();
    trader->addVehicle("wagon", "Eledhel");
    mapping saved = traderPersistence->serializeTrader(trader);
    ExpectTrue(mappingp(saved["trader"]["company"]
        ["recurring local market orders"]));

    m_delete(saved["trader"]["company"],
        "recurring local market orders");
    traderPersistence->loadTrader(trader, saved, persistence);
    ExpectEq(0, sizeof(trader->getRecurringLocalMarketOrders()),
        "Older trader snapshots default to an empty recurring-order map");

    saved = traderPersistence->serializeTrader(trader);
    saved["trader"]["company"]["recurring local market orders"] = ([
        "invalid-order": ([
            "port": "Eledhel",
            "commodity": "/lib/instances/items/materials/wood/oak.c",
            "action": "buy",
            "quantity": 101,
            "cadence": 3600,
            "next execution": time() + 3600,
            "unit price limit": 1000,
            "total spend cap": 10000,
            "spent": 0,
            "reserve stock": 0,
            "partial policy": "allow-partial",
            "status": "active"
        ])
    ]);
    string failure = catch(traderPersistence->loadTrader(trader, saved,
        persistence); nolog);
    ExpectTrue(stringp(failure) && sizeof(failure),
        "Saved order quantities above the execution bound are rejected");
    destruct(persistence);
    destruct(trader);
}

/////////////////////////////////////////////////////////////////////////////
void TravelEncounterCooldownsRoundTripAndRejectInvalidSnapshots()
{
    object persistence = clone_object("/lib/realizations/player.c");
    object traderPersistence = getService("traderPersistence");
    object trader = clone_object(
        "/lib/tests/support/services/mockPlayer.c");
    trader->Name(sprintf("travel-cooldown%d%d", time(),
        random(1000000000)));
    trader->initializeTrader();
    trader->addVehicle("wagon", "Eledhel");
    string cooldownKey = "travel-event:storm";
    trader->setTravelEncounterCooldowns(([ cooldownKey: 123456 ]));

    mapping saved = traderPersistence->serializeTrader(trader);
    trader->setTravelEncounterCooldowns(([]));
    traderPersistence->loadTrader(trader, saved, persistence);
    ExpectEq(123456, trader->getTravelEncounterCooldowns()[cooldownKey],
        "Encounter cooldowns survive trader persistence restore");

    saved = traderPersistence->serializeTrader(trader);
    saved["trader"]["company"]["travel encounter cooldowns"] = ([
        cooldownKey: "invalid expiry"
    ]);
    string failure = catch(traderPersistence->loadTrader(trader, saved,
        persistence); nolog);
    ExpectTrue(stringp(failure) && sizeof(failure),
        "Invalid cooldown expiry values are rejected");
    destruct(persistence);
    destruct(trader);
}

/////////////////////////////////////////////////////////////////////////////
void TradingBusinessOperationsLiveInService()
{
    object service = getService("trading");
    object warehouseService = getService("warehouse");

    ExpectTrue(function_exists("depositMoney", service));
    ExpectTrue(function_exists("getTradingNetWorth", service));
    ExpectTrue(function_exists("setupStartingChoice", service));
    ExpectTrue(function_exists("requiresStartingChoice", service));
    ExpectTrue(function_exists("setFirmName", service));
    ExpectTrue(function_exists("storeInWarehouse", warehouseService));
    ExpectTrue(function_exists("transferWarehouseToVehicle",
        warehouseService));
    ExpectTrue(function_exists("isVehicleOnPendingJourney",
        getService("travel")));
    ExpectFalse(function_exists("depositMoney", Trader));
    ExpectFalse(function_exists("getTradingNetWorth", Trader));
    ExpectFalse(function_exists("setupStartingChoice", Trader));
    ExpectFalse(function_exists("requiresStartingChoice", Trader));
    ExpectFalse(function_exists("setFirmName", Trader));
    ExpectFalse(function_exists("storeInWarehouse", Trader));
    ExpectFalse(function_exists("transferWarehouseToVehicle", Trader));
    ExpectFalse(function_exists("isVehicleOnPendingJourney", Trader));
}

/////////////////////////////////////////////////////////////////////////////
void SetFirmNameBehavesCorrectly()
{
    object service = getService("trading");
    service->setFirmName(Trader, "Test Trading Co");
    ExpectEq("Test Trading Co", Trader->getFirmName());

    string longName = "This is a very long trading company name that should be truncated";
    service->setFirmName(Trader, longName);
    ExpectEq(23, sizeof(Trader->getFirmName()));
    ExpectEq("This is a very long tra", Trader->getFirmName());

    service->setFirmName(Trader, 0);
    ExpectEq("This is a very long tra", Trader->getFirmName());
    service->setFirmName(Trader, "");
    ExpectEq("This is a very long tra", Trader->getFirmName());
}

/////////////////////////////////////////////////////////////////////////////
void SetupStartingChoiceSetsCorrectValues()
{
    ExpectEq(1, getService("trading")->setupStartingChoice(Trader, 1));
    ExpectEq(400, Trader->getCash());
    ExpectEq(5000, Trader->getDebt());
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Trader,
        Trader->getCurrentLocation()),
        "Starting trader setup must not create storage implicitly.");

    Trader->addCash(75);
    ExpectEq(0, getService("trading")->setupStartingChoice(Trader, 2));
    ExpectEq(475, Trader->getCash());
    ExpectEq(5000, Trader->getDebt());

    object debtFreeTrader = clone_object("/lib/modules/trader.c");
    debtFreeTrader->initializeTrader();
    ExpectEq(1,
        getService("trading")->setupStartingChoice(debtFreeTrader, 2));
    ExpectEq(0, debtFreeTrader->getCash());
    ExpectEq(0, debtFreeTrader->getDebt());
    ExpectEq(1, sizeof(debtFreeTrader->getVehicles()));
    destruct(debtFreeTrader);
}

/////////////////////////////////////////////////////////////////////////////
void AddCashBehavesCorrectly()
{
    getService("trading")->setupStartingChoice(Trader, 1);
    int initial = Trader->getCash();
    Trader->addCash(100);
    ExpectEq(initial + 100, Trader->getCash());

    Trader->addCash(-1000);
    ExpectEq(0, Trader->getCash());

    int result = Trader->addCash("invalid");
    ExpectEq(0, result);
    ExpectEq(0, Trader->getCash());
}

/////////////////////////////////////////////////////////////////////////////
void DepositAndWithdrawMoneyBehaveCorrectly()
{
    getService("trading")->setupStartingChoice(Trader, 1);
    int result = getService("trading")->depositMoney(Trader, 200);
    ExpectEq(1, result);
    ExpectEq(200, Trader->getCash());
    ExpectEq(200, Trader->getBank());

    result = getService("trading")->depositMoney(Trader, 500);
    ExpectEq(0, result);
    ExpectEq(200, Trader->getCash());
    ExpectEq(200, Trader->getBank());

    result = getService("trading")->depositMoney(Trader, -100);
    ExpectEq(0, result);

    result = getService("trading")->withdrawMoney(Trader, 100);
    ExpectEq(1, result);
    ExpectEq(300, Trader->getCash());
    ExpectEq(100, Trader->getBank());

    result = getService("trading")->withdrawMoney(Trader, 200);
    ExpectEq(0, result);
    ExpectEq(300, Trader->getCash());
    ExpectEq(100, Trader->getBank());
}

/////////////////////////////////////////////////////////////////////////////
void BorrowAndRepayDebtBehaveCorrectly()
{
    getService("trading")->setupStartingChoice(Trader, 2);
    int result = getService("trading")->borrowMoney(Trader, 500);
    ExpectEq(1, result);
    ExpectEq(500, Trader->getCash());
    ExpectEq(500, Trader->getDebt());

    result = getService("trading")->borrowMoney(Trader, 2000);
    ExpectEq(0, result);

    result = getService("trading")->repayDebt(Trader, 200);
    ExpectEq(1, result);
    ExpectEq(300, Trader->getCash());
    ExpectEq(300, Trader->getDebt());

    result = getService("trading")->repayDebt(Trader, 10000);
    ExpectEq(0, result);

    result = getService("trading")->repayDebt(Trader, -100);
    ExpectEq(0, result);
}

/////////////////////////////////////////////////////////////////////////////
void BorrowingDoesNotIncreaseAvailableCredit()
{
    getService("trading")->setupStartingChoice(Trader, 2);
    Trader->addCash(1000);
    ExpectEq(2000, getService("trading")->getMaximumLoan(Trader));

    ExpectEq(1, getService("trading")->borrowMoney(Trader, 2000));
    ExpectEq(0, getService("trading")->getMaximumLoan(Trader));
    ExpectEq(0, getService("trading")->borrowMoney(Trader, 1));
}

/////////////////////////////////////////////////////////////////////////////
void InterestAccruesAcrossTheWorldYearBoundary()
{
    object environment = getService("environment");
    int originalYear = environment->currentYear();
    int originalDay = environment->currentDay();
    environment->setYear(1);
    environment->setDay(364);

    object interestTrader = clone_object("/lib/modules/trader.c");
    interestTrader->initializeTrader();
    interestTrader->addCash(2000);
    getService("trading")->depositMoney(interestTrader, 1000);
    getService("trading")->borrowMoney(interestTrader, 500);

    environment->advanceTime(30 * 1440);

    ExpectEq(550,
        getService("trading")->getTradingDebt(interestTrader),
        "Monthly debt interest must include elapsed days across years");
    ExpectEq(1005,
        getService("trading")->getTradingBank(interestTrader),
        "Monthly deposit interest must include elapsed days across years");

    destruct(interestTrader);
    environment->setYear(originalYear);
    environment->setDay(originalDay);
}

/////////////////////////////////////////////////////////////////////////////
void VehicleManagementWorks()
{
    object v1 = Trader->addVehicle("cart", "eledhel");
    object v2 = Trader->addVehicle("barge", "riverport");
    object *vehicles = Trader->getVehicles();
    ExpectTrue(sizeof(vehicles) >= 3);
    ExpectTrue(vehicles[1] == v1);
    ExpectTrue(vehicles[2] == v2);

    // Assign and unassign to trade run
    int assigned = Trader->assignVehicleToTradeRun("run1", v1);
    ExpectEq(1, assigned);
    object found = Trader->getVehicleForTradeRun("run1");
    ExpectTrue(found == v1);

    Trader->unassignVehicleFromTradeRun("run1");
    found = Trader->getVehicleForTradeRun("run1");
    ExpectFalse(objectp(found));
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseManagementWorks()
{
    mapping warehouse = Trader->getWarehouse("testport");
    ExpectEq(0, warehouse["capacity"]);
    ExpectTrue(mappingp(warehouse["inventory"]));
    ExpectEq(0, sizeof(warehouse["inventory"]));
    ExpectFalse(getService("warehouse")->hasWarehouseAtLocation(Trader,
        "testport"));

    Trader->addCash(500);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Trader, "testport"));
    warehouse = Trader->getWarehouse("testport");
    ExpectEq(10000, warehouse["capacity"]);
    ExpectTrue(warehouse["rent paid"] > time());

    int result = getService("warehouse")->storeInWarehouse(Trader,
        "/test/item", 100, "testport");
    ExpectEq(1, result);
    warehouse = Trader->getWarehouse("testport");
    ExpectEq(100, warehouse["inventory"]["/test/item"]);

    result = getService("warehouse")->storeInWarehouse(Trader,
        "/test/item", 15000, "testport");
    ExpectEq(0, result);

    getService("warehouse")->storeInWarehouse(Trader, "/test/item", 50,
        "testport");
    warehouse = Trader->getWarehouse("testport");
    ExpectEq(150, warehouse["inventory"]["/test/item"]);
}

/////////////////////////////////////////////////////////////////////////////
void LocationAndDateBehaveCorrectly()
{
    Trader->setCurrentLocation("hillgarath");
    ExpectEq("hillgarath", Trader->getCurrentLocation());

    string original = Trader->getCurrentLocation();
    Trader->setCurrentLocation(0);
    ExpectEq(original, Trader->getCurrentLocation());
    Trader->setCurrentLocation("");
    ExpectEq(original, Trader->getCurrentLocation());

    string date = getService("trading")->getTradingDateString();
    ExpectTrue(stringp(date));
}

/////////////////////////////////////////////////////////////////////////////
void TradingExperienceWorks()
{
    ExpectEq(0, Trader->getTradingExperience());
    getService("trading")->addTradingExperience(Trader, 50);
    ExpectEq(50, Trader->getTradingExperience());
    getService("trading")->addTradingExperience(Trader, 60);
    ExpectEq(10, Trader->getTradingExperience()); // Should reset after 100
}

/////////////////////////////////////////////////////////////////////////////
void ContractsWork()
{
    mapping contractData = ([
        "description": "Test contract",
        "reward": 1000,
        "deadline": time() + 86400
    ]);
    int result = Trader->acceptContract("contract_1", contractData);
    ExpectEq(1, result);

    mapping contracts = Trader->getActiveContracts();
    ExpectTrue(member(contracts, "contract_1"));
    ExpectEq("Test contract", contracts["contract_1"]["description"]);

    result = Trader->removeActiveContract("contract_1");
    ExpectEq(1, result);
    contracts = Trader->getActiveContracts();
    ExpectFalse(member(contracts, "contract_1"));

    result = Trader->removeActiveContract("nonexistent");
    ExpectEq(0, result);
}

/////////////////////////////////////////////////////////////////////////////
void GetTradingDataReturnsCompleteMapping()
{
    getService("trading")->setupStartingChoice(Trader, 1);
    getService("trading")->setFirmName(Trader, "Test Company");

    mapping data = getService("trading")->getTradingData(Trader);

    ExpectEq("Test Company", data["firm"]);
    ExpectEq(1, data["starting choice"]);
    ExpectEq(400, data["cash"]);
    ExpectEq(5000, data["debt"]);
    ExpectEq(Trader->getCurrentLocation(), data["location"]);
    ExpectTrue(pointerp(data["vehicles"]));
    ExpectTrue(mappingp(data["warehouse"]));
    ExpectTrue(stringp(data["date"]));
}

/////////////////////////////////////////////////////////////////////////////
// Additional edge cases and negative tests
void CannotAssignSameVehicleToMultipleTradeRuns()
{
    object v1 = Trader->addVehicle("cart", "eledhel");
    int assigned1 = Trader->assignVehicleToTradeRun("run1", v1);
    int assigned2 = Trader->assignVehicleToTradeRun("run2", v1);
    ExpectEq(1, assigned1);
    ExpectEq(0, assigned2);
}

/////////////////////////////////////////////////////////////////////////////
void UnassignNonexistentTradeRunDoesNothing()
{
    // Should not throw or error
    Trader->unassignVehicleFromTradeRun("not-a-run");
    // No assertion needed, just ensure no crash
}

/////////////////////////////////////////////////////////////////////////////
void GetVehicleForNonexistentTradeRunReturnsZero()
{
    object found = Trader->getVehicleForTradeRun("not-a-run");
    ExpectFalse(objectp(found));
}

/////////////////////////////////////////////////////////////////////////////
void StoreInWarehouseWithNoLocationUsesCurrent()
{
    Trader->setCurrentLocation("testport");
    Trader->addCash(500);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Trader, "testport"));
    int result = getService("warehouse")->storeInWarehouse(Trader,
        "/test/item", 10, 0);
    ExpectEq(1, result);
    mapping warehouse = Trader->getWarehouse("testport");
    ExpectEq(10, warehouse["inventory"]["/test/item"]);
}

/////////////////////////////////////////////////////////////////////////////
void GetWarehouseWithNoLocationUsesCurrent()
{
    Trader->setCurrentLocation("testport");
    Trader->addCash(500);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Trader, "testport"));
    mapping warehouse1 = Trader->getWarehouse(0);
    mapping warehouse2 = Trader->getWarehouse("testport");
    ExpectEq(warehouse1["capacity"], warehouse2["capacity"]);
}

/////////////////////////////////////////////////////////////////////////////
void StoreInWarehouseFailsIfOverCapacity()
{
    Trader->addCash(500);
    ExpectTrue(getService("warehouse")->leaseWarehouse(Trader, "testport"));
    int result = getService("warehouse")->storeInWarehouse(Trader,
        "/test/item", 20000, "testport");
    ExpectEq(0, result);
}

/////////////////////////////////////////////////////////////////////////////
void AcceptContractFailsWithInvalidInput()
{
    mapping emptyMapping = ([]);
    int result1 = Trader->acceptContract(0, emptyMapping);
    int result2 = Trader->acceptContract("test", 0);
    ExpectEq(0, result1);
    ExpectEq(0, result2);
    mapping contracts = Trader->getActiveContracts();
    ExpectEq(0, sizeof(contracts));
}

/////////////////////////////////////////////////////////////////////////////
void CompleteContractFailsWithNonexistentContract()
{
    int result = Trader->removeActiveContract("nonexistent");
    ExpectEq(0, result);
}

/////////////////////////////////////////////////////////////////////////////
void CompleteContractRemovesActiveContract()
{
    Trader->acceptContract("c1", ([
        "item type": "food",
        "quantity": 10,
        "destination": "eledhel",
        "reward": 500,
        "description": "Deliver food"
    ]));
    ExpectEq(1, sizeof(Trader->getActiveContracts()));
    ExpectEq(1, Trader->completeContract("c1"));
    ExpectEq(0, sizeof(Trader->getActiveContracts()));
}

/////////////////////////////////////////////////////////////////////////////
void GetNetWorthCalculatesCorrectly()
{
    Trader->addCash(1000);
    getService("trading")->depositMoney(Trader, 500);
    // cash=500, bank=500, wagon cost=250, net=1250
    int netWorth = getService("trading")->getTradingNetWorth(Trader);
    ExpectTrue(netWorth >= 1250,
        "Net worth should include cash + bank + vehicle value");
}

/////////////////////////////////////////////////////////////////////////////
void GetNetWorthAccountsForDebt()
{
    Trader->addCash(2000);
    getService("trading")->borrowMoney(Trader, 1000);
    int netWorth = getService("trading")->getTradingNetWorth(Trader);
    // cash=3000, debt=1000, plus vehicle value
    // net = 3000 + vehicleValue - 1000
    int cashPlusVehicleMinusDebt = Trader->getCash() +
        Trader->getBank() - Trader->getDebt();
    ExpectTrue(netWorth >= cashPlusVehicleMinusDebt,
        "Net worth should account for debt");
}

/////////////////////////////////////////////////////////////////////////////
void IsBankruptReturnsFalseWithCash()
{
    Trader->addCash(100);
    ExpectFalse(getService("trading")->isTradingBankrupt(Trader));
}

/////////////////////////////////////////////////////////////////////////////
void IsBankruptReturnsFalseWithVehicles()
{
    // Trader has a vehicle from Setup, even with 0 cash not bankrupt
    ExpectFalse(getService("trading")->isTradingBankrupt(Trader));
}

/////////////////////////////////////////////////////////////////////////////
void CanRetireReturnsFalseWhenPoor()
{
    Trader->addCash(100);
    ExpectFalse(getService("trading")->canRetireFromTrading(Trader));
}

/////////////////////////////////////////////////////////////////////////////
void CanRetireReturnsTrueWhenWealthy()
{
    Trader->addCash(200000);
    ExpectTrue(getService("trading")->canRetireFromTrading(Trader));
}

/////////////////////////////////////////////////////////////////////////////
void GetRetirementRatingScalesWithWealth()
{
    Trader->addCash(50000);
    ExpectEq("Struggling Peddler",
        getService("trading")->getTradingRetirementRating(Trader));

    Trader->addCash(50000);
    ExpectEq("Successful Merchant",
        getService("trading")->getTradingRetirementRating(Trader));

    Trader->addCash(200000);
    ExpectEq("Wealthy Trader",
        getService("trading")->getTradingRetirementRating(Trader));

    Trader->addCash(300000);
    ExpectEq("Master Merchant",
        getService("trading")->getTradingRetirementRating(Trader));

    Trader->addCash(500000);
    ExpectEq("Trade Emperor",
        getService("trading")->getTradingRetirementRating(Trader));
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Vehicle;
object Vehicle2;
object QuantitySelector;
object MockPort;
object LocalMarketPort;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "resetPlayerMessages",
        "setupPlayerWithCash",
        "setupVehicleWithCargo",
        "navigateToQuantitySelector",
        "findMenuOption",
        "getPlayerCargoQuantity",
        "createTargetsMapping"
    });
}

/////////////////////////////////////////////////////////////////////////////
private void setupPlayerWithCash(int amount)
{
    getService("trading")->setupStartingChoice(Player, 1);
    if (amount > 400)
    {
        Player.addCash(amount - 400);
    }
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("testtrader");
    Player.colorConfiguration("none");
    Player.addCommands();
    Player.initializeTrader();

    MockPort = clone_object("/lib/tests/support/environment/mockTradePort.c");

    setupPlayerWithCash(10000);

    Vehicle = Player.addVehicle("wagon", MockPort->getPortName());
    Vehicle.set("vehicle type", "wagon");
    Vehicle.set("name", "Test Wagon");
    move_object(Vehicle, Player);

    Vehicle2 = Player.addVehicle("covered wagon", MockPort->getPortName());
    Vehicle2.set("vehicle type", "covered wagon");
    Vehicle2.set("name", "Test Cart");
    move_object(Vehicle2, Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(QuantitySelector)) destruct(QuantitySelector);
    if (objectp(Player)) destruct(Player);
    if (objectp(Vehicle)) destruct(Vehicle);
    if (objectp(Vehicle2)) destruct(Vehicle2);
    if (objectp(MockPort)) destruct(MockPort);
    if (objectp(LocalMarketPort)) destruct(LocalMarketPort);
}

/////////////////////////////////////////////////////////////////////////////
private void resetPlayerMessages()
{
    if (Player && function_exists("resetCatchList", Player))
    {
        Player.resetCatchList();
    }
}

/////////////////////////////////////////////////////////////////////////////
private void setupVehicleWithCargo(object vehicle, string item, int quantity)
{
    if (objectp(vehicle))
    {
        vehicle.addCargo(item, quantity);
    }
}

/////////////////////////////////////////////////////////////////////////////
private int getPlayerCargoQuantity(object vehicle, string item)
{
    return objectp(vehicle) ? vehicle.getCargoQuantity(item) : 0;
}

/////////////////////////////////////////////////////////////////////////////
private mapping createTargetsMapping(string action, string item)
{
    mapping targets = ([]);
    if (action == "sell")
    {
        if (Vehicle->getCargoQuantity(item) > 0)
        {
            targets["Test Wagon"] = ([
                "object": Vehicle,
                "maxQuantity": Vehicle->getCargoQuantity(item)
            ]);
        }
        if (Vehicle2->getCargoQuantity(item) > 0)
        {
            targets["Test Cart"] = ([
                "object": Vehicle2,
                "maxQuantity": Vehicle2->getCargoQuantity(item)
            ]);
        }
    }
    else if (action == "buy")
    {
        if (Vehicle->getFreeSpace() > 0)
        {
            targets["Test Wagon"] = ([
                "object": Vehicle,
                "maxQuantity": Vehicle->getFreeSpace()
            ]);
        }
        if (Vehicle2->getFreeSpace() > 0)
        {
            targets["Test Cart"] = ([
                "object": Vehicle2,
                "maxQuantity": Vehicle2->getFreeSpace()
            ]);
        }
    }
    return targets;
}

/////////////////////////////////////////////////////////////////////////////
private void navigateToQuantitySelector(string item, int price, string action, int singleSource)
{
    resetPlayerMessages();
    if (objectp(QuantitySelector)) destruct(QuantitySelector);
    QuantitySelector = clone_object("/lib/modules/domains/trading/selectors/quantitySelector.c");
    mapping targets = createTargetsMapping(action, item);
    QuantitySelector.setItem(item);
    QuantitySelector.setPrice(price);
    QuantitySelector.setAction(action);
    QuantitySelector.setPort(MockPort);
    QuantitySelector.setTargets(targets);
    if (singleSource)
    {
        QuantitySelector.setSingleSource(1);
    }
    move_object(QuantitySelector, Player);
    QuantitySelector.initiateSelector(Player);
}

/////////////////////////////////////////////////////////////////////////////
private string findMenuOption(string optionText)
{
    string ret = "0";
    string message = Player.caughtMessage();
    string *lines = explode(message, "\n");
    foreach (string line in lines)
    {
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
        if (sizeof(regexp(({ line }), optionText)))
        {
            ret = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
            break;
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
void QuantitySelectorDisplaysTargetSelection()
{
    setupVehicleWithCargo(Vehicle, "/lib/instances/items/materials/metal/iron.c", 8);
    setupVehicleWithCargo(Vehicle2, "/lib/instances/items/materials/metal/iron.c", 5);

    navigateToQuantitySelector("/lib/instances/items/materials/metal/iron.c", 100, "sell", 0);
    string message = Player.caughtMessage();
    ExpectSubStringMatch("Select which vehicle/warehouse", message);
    ExpectSubStringMatch("Test Wagon", message);
    ExpectSubStringMatch("Test Cart", message);
    ExpectSubStringMatch("Cancel", message);
}

/////////////////////////////////////////////////////////////////////////////
void QuantitySelectorDisplaysQuantityOptionsAfterTargetSelection()
{
    setupVehicleWithCargo(Vehicle, "/lib/instances/items/materials/metal/iron.c", 8);
    navigateToQuantitySelector("/lib/instances/items/materials/metal/iron.c", 100, "sell", 0);
    string targetOption = findMenuOption("Test Wagon");
    ExpectTrue(targetOption != "0", "Test Wagon target should be available");
    command(targetOption, Player);
    string message = Player.caughtMessage();
    ExpectSubStringMatch("How many", message);
    ExpectSubStringMatch("Iron", message);
    ExpectSubStringMatch("sell", message);
    ExpectSubStringMatch("Test Wagon", message);
    ExpectSubStringMatch("1 unit", message);
    ExpectSubStringMatch("5 units", message);
    ExpectSubStringMatch("All units", message);
    ExpectSubStringMatch("Custom Quantity", message);
    ExpectSubStringMatch("Cancel", message);
}

/////////////////////////////////////////////////////////////////////////////
void QuantitySelectorAllowsQuickQuantitySelectionReturnsToTargetMenu()
{
    setupVehicleWithCargo(Vehicle, "/lib/instances/items/materials/metal/iron.c", 8);
    navigateToQuantitySelector("/lib/instances/items/materials/metal/iron.c", 100, "sell", 0);
    string targetOption = findMenuOption("Test Wagon");
    command(targetOption, Player);
    string quantityOption = findMenuOption("5 units");
    command(quantityOption, Player);
    // After selecting a quantity, you return to target selection
    string message = Player.caughtMessage();
    ExpectSubStringMatch("Select which vehicle/warehouse", message);
    ExpectSubStringMatch("Test Wagon", message);
    ExpectSubStringMatch("Cancel", message);
}

/////////////////////////////////////////////////////////////////////////////
void MultipleTargetsReviewAndCommitOneLocalMarketOrder()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    setupVehicleWithCargo(Vehicle, oak, 3);
    setupVehicleWithCargo(Vehicle2, oak, 2);

    LocalMarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    LocalMarketPort->setPortName(MockPort->getPortName());
    LocalMarketPort->configureLocalMarketItemWithSpreadAndBudget(oak, 1.0,
        0, 10, 0, 1000000, 250);
    mapping preview = LocalMarketPort->previewLocalMarketOrder(
        oak, 5, "sell");
    int expectedCash = Player->getCash() + preview["total"];

    QuantitySelector = clone_object(
        "/lib/modules/domains/trading/selectors/quantitySelector.c");
    mapping targets = createTargetsMapping("sell", oak);
    QuantitySelector->setItem(oak);
    QuantitySelector->setPrice(100);
    QuantitySelector->setAction("sell");
    QuantitySelector->setPort(LocalMarketPort);
    QuantitySelector->setTargets(targets);
    move_object(QuantitySelector, Player);
    QuantitySelector->initiateSelector(Player);

    string option = findMenuOption("Test Wagon");
    ExpectTrue(option != "0", "First vehicle should be selectable");
    command(option, Player);
    option = findMenuOption("All units");
    ExpectTrue(option != "0", "First vehicle quantity should be selectable");
    command(option, Player);
    option = findMenuOption("Test Cart");
    ExpectTrue(option != "0", "Second vehicle should remain selectable");
    command(option, Player);
    option = findMenuOption("All units");
    ExpectTrue(option != "0", "Second vehicle quantity should be selectable");
    command(option, Player);
    option = findMenuOption("Review order");
    ExpectTrue(option != "0", "Combined order should be reviewable");
    command(option, Player);

    string review = Player->caughtMessage();
    ExpectSubStringMatch("5 units", review);
    ExpectSubStringMatch("Executable: 5 units", review);
    ExpectSubStringMatch(sprintf("first unit: %d gold",
        preview["first unit price"]), review);
    ExpectSubStringMatch(sprintf("last unit: %d gold",
        preview["last unit price"]), review);
    ExpectSubStringMatch(sprintf("average: %.2f gold",
        preview["average unit price"]), review);
    ExpectSubStringMatch("Market adjustment: -2.50%", review);
    option = findMenuOption("Confirm order");
    ExpectTrue(option != "0", "Reviewed order should be confirmable");
    command(option, Player);

    ExpectTrue(QuantitySelector->transactionSucceeded());
    ExpectEq(5, QuantitySelector->getCompletedQuantity());
    ExpectEq(0, Vehicle->getCargoQuantity(oak));
    ExpectEq(0, Vehicle2->getCargoQuantity(oak));
    ExpectEq(5, LocalMarketPort->getLocalMarketStock(oak));
    ExpectEq(expectedCash, Player->getCash());
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketReviewExplainsResidualCargoWhenCapacityIsLimited()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    setupVehicleWithCargo(Vehicle, oak, 2);
    setupVehicleWithCargo(Vehicle2, oak, 2);
    LocalMarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    LocalMarketPort->setPortName(MockPort->getPortName());
    LocalMarketPort->configureLocalMarketItemWithSpreadAndBudget(oak, 1.0,
        0, 2, 0, 1000000, 0);

    QuantitySelector = clone_object(
        "/lib/modules/domains/trading/selectors/quantitySelector.c");
    QuantitySelector->setItem(oak);
    QuantitySelector->setPrice(100);
    QuantitySelector->setAction("sell");
    QuantitySelector->setPort(LocalMarketPort);
    QuantitySelector->setTargets(createTargetsMapping("sell", oak));
    move_object(QuantitySelector, Player);
    QuantitySelector->initiateSelector(Player);

    string option = findMenuOption("Test Wagon");
    command(option, Player);
    option = findMenuOption("All units");
    command(option, Player);
    option = findMenuOption("Test Cart");
    command(option, Player);
    option = findMenuOption("All units");
    command(option, Player);
    option = findMenuOption("Review order");
    command(option, Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("The market can accept only 2 of 4 units", message);
    ExpectSubStringMatch("2 units will remain aboard your vehicles", message);
    ExpectEq(2, Vehicle->getCargoQuantity(oak));
    ExpectEq(2, Vehicle2->getCargoQuantity(oak));
    ExpectEq(0, LocalMarketPort->getLocalMarketStock(oak));
}

/////////////////////////////////////////////////////////////////////////////
void LocalMarketSelectionExplainsCapacityChangedBeforeSettlement()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    setupVehicleWithCargo(Vehicle, oak, 2);
    LocalMarketPort = clone_object(
        "/lib/tests/support/environment/mockLocalMarketPort.c");
    LocalMarketPort->setPortName(MockPort->getPortName());
    LocalMarketPort->configureLocalMarketItemWithSpreadAndBudget(oak, 1.0,
        0, 2, 0, 1000000, 0);

    QuantitySelector = clone_object(
        "/lib/modules/domains/trading/selectors/quantitySelector.c");
    QuantitySelector->setItem(oak);
    QuantitySelector->setPrice(100);
    QuantitySelector->setAction("sell");
    QuantitySelector->setPort(LocalMarketPort);
    QuantitySelector->setTargets(createTargetsMapping("sell", oak));
    QuantitySelector->setSingleSource(1);
    move_object(QuantitySelector, Player);
    QuantitySelector->initiateSelector(Player);

    mapping competingQuote = LocalMarketPort->quoteLocalMarketOrder(oak, 1,
        "sell");
    ExpectTrue(LocalMarketPort->settleLocalMarketQuoteForTest(
        competingQuote["id"]));
    string option = findMenuOption("All units");
    command(option, Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("The market can accept only 1 of 2 units", message);
    ExpectSubStringMatch("1 unit will remain aboard your vehicles", message);
    ExpectEq(2, Vehicle->getCargoQuantity(oak));
    ExpectEq(1, LocalMarketPort->getLocalMarketStock(oak));
}

/////////////////////////////////////////////////////////////////////////////
void QuantitySelectorAllowsCustomQuantityReturnsToTargetMenu()
{
    setupVehicleWithCargo(Vehicle, "/lib/instances/items/materials/metal/iron.c", 8);
    navigateToQuantitySelector("/lib/instances/items/materials/metal/iron.c", 100, "sell", 0);
    string targetOption = findMenuOption("Test Wagon");
    command(targetOption, Player);
    string customOption = findMenuOption("Custom Quantity");
    ExpectTrue(customOption != "0", "Custom Quantity option should be available");
    command(customOption, Player);
    command("3", Player);
    // After entering custom quantity, you return to target selection
    string message = Player.caughtMessage();
    ExpectSubStringMatch("Select which vehicle/warehouse", message);
    ExpectSubStringMatch("Test Wagon", message);
    ExpectSubStringMatch("Cancel", message);
}

/////////////////////////////////////////////////////////////////////////////
void QuantitySelectorPreventsInvalidCustomQuantity()
{
    setupVehicleWithCargo(Vehicle, "/lib/instances/items/materials/metal/iron.c", 3);
    navigateToQuantitySelector("/lib/instances/items/materials/metal/iron.c", 100, "sell", 0);
    string targetOption = findMenuOption("Test Wagon");
    command(targetOption, Player);
    string customOption = findMenuOption("Custom Quantity");
    command(customOption, Player);
    command("5", Player);
    string message = implode(Player.caughtMessages(), "\n");
    ExpectSubStringMatch("Invalid quantity", message);
    ExpectSubStringMatch("Must be between", message);
}

/////////////////////////////////////////////////////////////////////////////
void QuantitySelectorHandlesInvalidInput()
{
    setupVehicleWithCargo(Vehicle, "/lib/instances/items/materials/metal/iron.c", 5);
    navigateToQuantitySelector("/lib/instances/items/materials/metal/iron.c", 100, "sell", 0);
    string targetOption = findMenuOption("Test Wagon");
    command(targetOption, Player);
    string customOption = findMenuOption("Custom Quantity");
    command(customOption, Player);
    command("notanumber", Player);
    string message = implode(Player.caughtMessages(), "\n");
    ExpectSubStringMatch("Invalid quantity", message);
}

/////////////////////////////////////////////////////////////////////////////
void QuantitySelectorAllowsCancelFromTargetMenu()
{
    setupVehicleWithCargo(Vehicle, "/lib/instances/items/materials/metal/iron.c", 5);
    navigateToQuantitySelector("/lib/instances/items/materials/metal/iron.c", 100, "sell", 0);
    string cancelOption = findMenuOption("Cancel");
    ExpectTrue(cancelOption != "0", "Cancel option should be available");
    command(cancelOption, Player);
    // After cancel, selector is aborted, no transaction, no summary
    string message = Player.caughtMessage();
    ExpectTrue(sizeof(message) > 0, "Should get a cancel/abort message or return to previous menu");
}

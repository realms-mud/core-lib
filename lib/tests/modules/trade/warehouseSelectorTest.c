//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Port;
object Selector;
object Vehicle;
string ItemPath = "/lib/instances/items/materials/metal/iron.c";

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "findMenuOption" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("warehouseselectortest");
    Player.colorConfiguration("none");
    Player.charsetConfiguration("ascii");
    Player.addCommands();
    Player.initializeTrader();

    Port = clone_object("/lib/tests/support/environment/mockTradePort.c");
    Port->setPortName("Eledhel");
    Vehicle = Player->addVehicle("barge", "Eledhel");
    mapping blueprint = getService("vehicle")->queryVehicleBlueprint("barge");
    Vehicle->initializeVehicle(blueprint);
    getService("warehouse")->storeInWarehouse(Player, ItemPath, 4,
        "Eledhel");

    object oak = clone_object(
        "/lib/instances/items/materials/wood/oak.c");
    oak->set("quantity", 5);
    move_object(oak, Player);

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/warehouseSelector.c");
    Selector->setPort(Port);
    move_object(Selector, Player);
    Selector->initiateSelector(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Selector)) destruct(Selector);
    if (objectp(Player)) destruct(Player);
    if (objectp(Port)) destruct(Port);
}

/////////////////////////////////////////////////////////////////////////////
private string findMenuOption(string optionText)
{
    string result = "0";
    string message = Player.caughtMessage();
    foreach (string line in explode(message, "\n"))
    {
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
        if (sizeof(regexp(({ line }), optionText)))
        {
            result = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
            break;
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseMenuCompletesALocalCargoTransfer()
{
    ExpectSubStringMatch("Warehouse Management", Player.caughtMessage());
    ExpectEq("0", findMenuOption("Pay Warehouse Rent"),
        "Warehouse selector must not offer unimplemented rent actions.");

    string option = findMenuOption(
        "Transfer Cargo Between Warehouse and Vehicle");
    ExpectTrue(option != "0", "The warehouse menu should offer transfers");
    command(option, Player);
    ExpectSubStringMatch("Choose a local warehouse transfer at Eledhel",
        Player.caughtMessage());

    option = findMenuOption("Load Warehouse Cargo into a Vehicle");
    ExpectTrue(option != "0", "Warehouse stock should permit loading");
    command(option, Player);
    ExpectSubStringMatch("Select the local vehicle to receive warehouse cargo",
        Player.caughtMessage());
    option = findMenuOption("Barge");
    ExpectTrue(option != "0", "The local barge should be selectable");
    command(option, Player);
    ExpectSubStringMatch("Select the warehouse item to load",
        Player.caughtMessage());
    option = findMenuOption("iron.c");
    ExpectTrue(option != "0", "Stored iron should be selectable");
    command(option, Player);
    ExpectSubStringMatch("Select a quantity of", Player.caughtMessage());
    option = findMenuOption("Custom Quantity");
    ExpectTrue(option != "0", "A custom quantity should be available");
    command(option, Player);
    command("2", Player);
    ExpectSubStringMatch("Transferred 2 units",
        implode(Player.caughtMessages(), "\n"));

    mapping warehouse = Player->getWarehouse("Eledhel");
    ExpectEq(2, warehouse["inventory"][ItemPath]);
    ExpectEq(2, Vehicle->getCargoQuantity(ItemPath));
}

/////////////////////////////////////////////////////////////////////////////
void WarehouseMenuCompletesPersonalDepositAndWithdrawal()
{
    string option = findMenuOption("Transfer Personal Inventory");
    ExpectTrue(option != "0",
        "The warehouse menu should offer personal inventory transfers");
    command(option, Player);
    ExpectSubStringMatch("Choose a personal inventory transfer at Eledhel",
        Player->caughtMessage());

    option = findMenuOption("Deposit Personal Inventory into Warehouse");
    ExpectTrue(option != "0", "Oak should be eligible for deposit");
    command(option, Player);
    option = findMenuOption("Oak");
    ExpectTrue(option != "0", "The carried Oak stack should be selectable");
    command(option, Player);
    option = findMenuOption("Custom Quantity");
    ExpectTrue(option != "0",
        "A custom quantity should be available for the deposit");
    command(option, Player);
    command("2", Player);
    ExpectSubStringMatch("Transferred 2 units",
        implode(Player->caughtMessages(), "\n"));

    string oakPath = "/lib/instances/items/materials/wood/oak.c";
    ExpectEq(2, Player->getWarehouse("Eledhel")["inventory"][oakPath]);
    mapping personalInventory = getService("warehouse")->
        getPersonalWarehouseInventory(Player);
    ExpectEq(3, personalInventory[oakPath]);

    option = findMenuOption("Transfer Personal Inventory");
    ExpectTrue(option != "0",
        "Warehouse management should be available after a deposit");
    command(option, Player);
    option = findMenuOption("Withdraw Warehouse Items to Personal Inventory");
    ExpectTrue(option != "0", "Stored Oak should be withdrawable");
    command(option, Player);
    option = findMenuOption("Oak");
    ExpectTrue(option != "0", "Stored Oak should be selectable");
    command(option, Player);
    option = findMenuOption("1 unit");
    ExpectTrue(option != "0", "A one-unit withdrawal should be offered");
    command(option, Player);
    ExpectSubStringMatch("Transferred 1 unit",
        implode(Player->caughtMessages(), "\n"));

    ExpectEq(1, Player->getWarehouse("Eledhel")["inventory"][oakPath]);
    personalInventory = getService("warehouse")->
        getPersonalWarehouseInventory(Player);
    ExpectEq(4, personalInventory[oakPath]);
}

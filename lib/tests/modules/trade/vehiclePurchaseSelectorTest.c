//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "resetPlayerMessages",
        "findOptionByText",
        "onSelectorCompleted"
    });
}

/////////////////////////////////////////////////////////////////////////////
public void onSelectorCompleted(object caller)
{
    if (objectp(caller))
    {
        caller->cleanUp();
    }
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/vehiclePurchaseSelector.c");
    Selector->setLocation("eledhel");

    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("purchasetest");
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Player->addPlayerHolding("eledhel trading post");
    Player->initializeTrader();
    Player->addCash(10000);
    Player->addSkillPoints(10);
    Player->advanceSkill("carpentry", 2);
    Player->addResearchPoints(1);
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/crafting/materials/craftCommonWood.c"),
        "The test player must learn common wood crafting");
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/vehicles/craftVehicles.c"),
        "The test player must meet the vehicle construction prerequisite");
    ExpectTrue(Player->initiateResearch(
        "/lib/instances/research/vehicles/wagons/"
            "basic-wagon-construction.c"),
        "The test player must meet the handcart prerequisite");

    move_object(Selector, Player);
    Selector->registerEvent(this_object());
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void resetPlayerMessages()
{
    if (Player && function_exists("resetCatchList", Player))
    {
        Player->resetCatchList();
    }
}

/////////////////////////////////////////////////////////////////////////////
private string findOptionByText(string searchText)
{
    string result = "0";
    string message = Player->caughtMessage();
    if (!message || message == "")
    {
        return result;
    }
    string *lines = explode(message, "\n");

    foreach (string line in lines)
    {
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
        if (sizeof(regexp(({ line }), searchText)))
        {
            result = regreplace(line,
                "^[^0-9]*([0-9]+).*", "\\1", 1);
            break;
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
void PurchaseMenuDisplaysAvailableVehicles()
{
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Purchase Vehicle", message);
    ExpectSubStringMatch("Return to Vehicle Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void PurchaseMenuShowsCostsInGold()
{
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("gold", message);
}

/////////////////////////////////////////////////////////////////////////////
void PurchasingVehicleCreatesItAtLocation()
{
    int initialCount = sizeof(Player->getVehiclesAtLocation("eledhel"));
    int initialCash = Player->getCash();

    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string handcartOption = findOptionByText("Handcart");
    resetPlayerMessages();
    command(handcartOption, Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("purchased", message);

    int newCount = sizeof(Player->getVehiclesAtLocation("eledhel"));
    ExpectTrue(newCount > initialCount,
        "A new vehicle should exist at eledhel");
    ExpectTrue(Player->getCash() < initialCash,
        "Cash should be deducted");
}

/////////////////////////////////////////////////////////////////////////////
void InvalidVehiclePurchaseDoesNotChargeOrChangeRoster()
{
    int initialCount = sizeof(Player->getVehiclesAtLocation("eledhel"));
    int initialCash = Player->getCash();
    object vehicleMgmt = getService("vehicleManagement");

    ExpectFalse(vehicleMgmt->purchaseVehicle(
        Player, "not a vehicle", "eledhel"));
    ExpectEq(initialCash, Player->getCash());
    ExpectEq(initialCount,
        sizeof(Player->getVehiclesAtLocation("eledhel")));
}

/////////////////////////////////////////////////////////////////////////////
void PurchaseMenuShowsInsufficientFundsWhenBroke()
{
    Player->addCash(-Player->getCash());

    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("insufficient funds", message);
}

/////////////////////////////////////////////////////////////////////////////
void ReturnOptionExitsPurchaseMenu()
{
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string exitOption = findOptionByText("Return to Vehicle Menu");
    command(exitOption, Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Return to Vehicle Menu", message);
}

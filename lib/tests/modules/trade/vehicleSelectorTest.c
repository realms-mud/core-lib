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
        "__inline_lib_tests_modules_trade_vehicleSelectorTest_c_161_#0000",
        "resetPlayerMessages",
        "getMenuOptionNumber", 
        "setupPlayerVehicles",
        "setupPlayerHenchmen",
        "findOptionByText",
        "getFirstVehicleOfType",
        "navigateToVehicleMenu"
    });
}

/////////////////////////////////////////////////////////////////////////////
private void setupPlayerVehicles()
{
    // Use the trader's addVehicle method correctly - it takes type and location, returns the vehicle
    object handcart = Player->addVehicle("handcart", "eledhel");
    if (objectp(handcart))
    {
        object vehicleService = getService("vehicle");
        mapping blueprint = vehicleService->queryVehicleBlueprint("handcart");
        handcart->initializeVehicle(blueprint);
    }

    // Create a wagon with some cargo and crew
    object wagon = Player->addVehicle("wagon", "eledhel");
    if (objectp(wagon))
    {
        object vehicleService = getService("vehicle");
        mapping blueprint = vehicleService->queryVehicleBlueprint("wagon");
        wagon->initializeVehicle(blueprint);
        wagon->addCargo("grain", 5);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void setupPlayerHenchmen()
{
    Player->addHenchman("eledhel trading post", ([
        "name": "Gareth",
        "type": "sailor",
        "persona": "swordsman",
        "level": 10,
        "activity": "idle"
    ]));

    Player->addHenchman("eledhel trading post", ([
        "name": "Marcus",
        "type": "marine",
        "persona": "man-at-arms",
        "level": 10,
        "activity": "idle"
    ]));

    Player->addHenchman("hillgarath trading post", ([
        "name": "Finn",
        "type": "sailor",
        "persona": "swordsman",
        "level": 12,
        "activity": "idle"
    ]));
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Selector = clone_object("/lib/modules/domains/trading/selectors/vehicleSelector.c");
    Selector->setLocation("eledhel");

    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("bob");
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Player->addMoney(10000);
    Player->addPlayerHolding("eledhel trading post");
    Player->addPlayerHolding("hillgarath trading post");
    Player->initializeTrader();
    Player->addCash(10000);

    setupPlayerHenchmen();
    setupPlayerVehicles();

    move_object(Selector, Player);
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    destruct(Selector);
    destruct(Player);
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
private string getMenuOptionNumber(string optionText)
{
    string ret = "0";
    string message = Player->caughtMessage();
    if (message && (message != ""))
    {
        string *lines = explode(message, "\n");
        foreach (string line in lines)
        {
            // Remove ANSI codes for matching
            line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
            if (sizeof(regexp(({ line }), optionText)))
            {
                ret = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
                break;
            }
        }
    }
    return ret;
}

/////////////////////////////////////////////////////////////////////////////
private string findOptionByText(string searchText)
{
    string result = "0";
    string message = Player->caughtMessage();
    string *lines = explode(message, "\n");
    
    foreach (string line in lines)
    {
        line = regreplace(line, "\x1B\\[[0-9;]*[A-Za-z]", "", 1);
        if (sizeof(regexp(({ line }), searchText)))
        {
            result = regreplace(line, "^[^0-9]*([0-9]+).*", "\\1", 1);
            break;
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private object getFirstVehicleOfType(string vehicleType)
{
    object result = 0;
    object *vehicles = Player->getVehiclesAtLocation("eledhel");
    object *filteredVehicles = filter(vehicles, (: $1->query("vehicle type") == $2 :), vehicleType);
    
    if (sizeof(filteredVehicles))
    {
        result = filteredVehicles[0];
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private void navigateToVehicleMenu()
{
    resetPlayerMessages();
    Selector->initiateSelector(Player);
}

/////////////////////////////////////////////////////////////////////////////
void CorrectlyDisplaysVehicleManagementMenu()
{
    navigateToVehicleMenu();

    string message = Player->caughtMessage();
    
    ExpectSubStringMatch("Vehicle Management.*Main Menu", message);
    ExpectSubStringMatch("Purchase New Vehicle", message);
    ExpectSubStringMatch("View Vehicle Fleet", message);
    ExpectSubStringMatch("Manage Handcart", message);
    ExpectSubStringMatch("Manage Wagon", message);
    ExpectSubStringMatch("Exit Vehicle Management Menu", message);
}

///////////////////////////////////////////////////////////////////////////////
void DiscardCargoIsReachableAndRequiresConfirmation()
{
    object wagon = getFirstVehicleOfType("wagon");
    ExpectTrue(objectp(wagon));
    ExpectEq(5, wagon->getCargoQuantity("grain"));

    navigateToVehicleMenu();
    string discardOption = findOptionByText("Discard Cargo");
    ExpectTrue(discardOption != "0");
    command(discardOption, Player);
    ExpectSubStringMatch("grain x5", Player->caughtMessage());
    command(findOptionByText("grain x5"), Player);
    command("2", Player);
    ExpectEq(5, wagon->getCargoQuantity("grain"));

    command(findOptionByText("Confirm Permanent Discard"), Player);

    ExpectEq(3, wagon->getCargoQuantity("grain"));
    ExpectSubStringMatch("You permanently discarded 2 grain",
        implode(Player->caughtMessages(), "\n"));
}

///////////////////////////////////////////////////////////////////////////////
void DiscardCargoIsHiddenWhenLocalFleetIsEmpty()
{
    object wagon = getFirstVehicleOfType("wagon");
    ExpectTrue(objectp(wagon));
    wagon->set("cargo", ([]));

    navigateToVehicleMenu();

    ExpectEq(0, sizeof(regexp(({ Player->caughtMessage() }),
        "Discard Cargo")));
}

///////////////////////////////////////////////////////////////////////////////
//void PurchaseVehicleMenuDisplaysCorrectly()
//{
//    navigateToVehicleMenu();
//    string purchaseOption = findOptionByText("Purchase New Vehicle");
//    command(purchaseOption, Player);
//
//    string message = Player->caughtMessage();
//    
//    ExpectSubStringMatch("Purchase Vehicle", message);
//    ExpectSubStringMatch("Handcart.*\\$40", message);
//    ExpectSubStringMatch("Pushcart.*\\$50", message);
//    ExpectSubStringMatch("Wagon.*\\$250", message);
//    ExpectSubStringMatch("Return", message);
//}
//
///////////////////////////////////////////////////////////////////////////////
//void CanPurchaseVehicleWithSufficientFunds()
//{
//    int initialMoney = Player->getMoney();
//    int initialVehicleCount = sizeof(Player->getVehiclesAtLocation("eledhel"));
//    
//    navigateToVehicleMenu();
//    string purchaseOption = findOptionByText("Purchase New Vehicle");
//    command(purchaseOption, Player);
//    
//    string handcartOption = findOptionByText("Handcart.*\\$40");
//    command(handcartOption, Player);
//    
//    ExpectEq(initialMoney - 40, Player->getMoney());
//    ExpectEq(initialVehicleCount + 1, sizeof(Player->getVehiclesAtLocation("eledhel")));
//    ExpectSubStringMatch("purchased.*Handcart.*40 gold", Player->caughtMessage());
//}
//
///////////////////////////////////////////////////////////////////////////////
//void CannotPurchaseVehicleWithInsufficientFunds()
//{
//    Player->addMoney(-9900); // Leave only 100 gold
//    
//    navigateToVehicleMenu();
//    string purchaseOption = findOptionByText("Purchase New Vehicle");
//    command(purchaseOption, Player);
//    
//    string message = Player->caughtMessage();
//    
//    // Expensive vehicles should show "low $" indicator
//    ExpectSubStringMatch("Wagon.*low \\$", message);
//    ExpectSubStringMatch("Covered Wagon.*low \\$", message);
//}
//
///////////////////////////////////////////////////////////////////////////////
void ViewVehicleFleetDisplaysVehicleStatus()
{
    navigateToVehicleMenu();
    string fleetOption = findOptionByText("View Vehicle Fleet");
    resetPlayerMessages();
    command(fleetOption, Player);

    string message = Player->caughtMessage();

    ExpectSubStringMatch("Status", message);
    ExpectSubStringMatch("Location:", message);
    ExpectSubStringMatch("Structure:", message);
    ExpectSubStringMatch("Capacity:", message);
}

///////////////////////////////////////////////////////////////////////////////
void ManageVehicleDisplaysEnhancementOptions()
{
    navigateToVehicleMenu();
    string wagonOption = findOptionByText("Manage Wagon");
    resetPlayerMessages();
    command(wagonOption, Player);

    string message = Player->caughtMessage();

    ExpectSubStringMatch("Vehicle Enhancement", message);
    ExpectSubStringMatch("Manage Crew", message);
    ExpectSubStringMatch("Upgrade.*\\(", message);
    ExpectSubStringMatch("Return", message);
}

///////////////////////////////////////////////////////////////////////////////
void ExitReturnsToMainMenu()
{
    navigateToVehicleMenu();
    string exitOption = findOptionByText("Exit Vehicle Management");
    command(exitOption, Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Exit Vehicle Management", message);
}

///////////////////////////////////////////////////////////////////////////////
void VehicleCargoManagementWorks()
{
    object wagon = getFirstVehicleOfType("wagon");
    ExpectTrue(objectp(wagon));

    int initialUsed = wagon->getUsedSpace();
    ExpectTrue(wagon->addCargo("wood", 2));
    ExpectEq(initialUsed + 2, wagon->getUsedSpace());

    ExpectTrue(wagon->removeCargo("grain", 3));
    ExpectEq(2, wagon->getCargoQuantity("grain"));
}

///////////////////////////////////////////////////////////////////////////////
void VehicleDamageAndRepairWorks()
{
    object wagon = getFirstVehicleOfType("wagon");
    ExpectTrue(objectp(wagon));

    int maxStructure = wagon->getMaxStructure();
    int initialStructure = wagon->getCurrentStructure();

    ExpectEq(10, wagon->takeDamage(10));
    ExpectEq(initialStructure - 10, wagon->getCurrentStructure());
    ExpectFalse(wagon->isDestroyed());

    ExpectEq(5, wagon->repair(5));
    ExpectEq(initialStructure - 5, wagon->getCurrentStructure());

    wagon->takeDamage(maxStructure);
    ExpectTrue(wagon->isDestroyed());
}

///////////////////////////////////////////////////////////////////////////////
void RepairServiceChargesOnlyAfterRepairSucceeds()
{
    object wagon = getFirstVehicleOfType("wagon");
    wagon->takeDamage(5);
    int initialCash = Player->getCash();
    int repairCost = (wagon->getMaxStructure() -
        wagon->getCurrentStructure()) * 5;
    object vehicleMgmt = getService("vehicleManagement");

    ExpectTrue(vehicleMgmt->repairVehicle(Player, wagon, "eledhel"));
    ExpectEq(wagon->getMaxStructure(), wagon->getCurrentStructure());
    ExpectEq(initialCash - repairCost, Player->getCash());
}

///////////////////////////////////////////////////////////////////////////////
void RepairRejectsVehicleAtAnotherLocationWithoutCharging()
{
    object wagon = getFirstVehicleOfType("wagon");
    wagon->takeDamage(5);
    int initialCash = Player->getCash();
    int initialStructure = wagon->getCurrentStructure();
    object vehicleMgmt = getService("vehicleManagement");

    ExpectFalse(vehicleMgmt->repairVehicle(Player, wagon, "hillgarath"));
    ExpectEq(initialCash, Player->getCash());
    ExpectEq(initialStructure, wagon->getCurrentStructure());
}

///////////////////////////////////////////////////////////////////////////////
void PurchaseOptionLaunchesPurchaseSelector()
{
    navigateToVehicleMenu();
    string purchaseOption = findOptionByText("Purchase New Vehicle");
    resetPlayerMessages();
    command(purchaseOption, Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Purchase Vehicle", message);
    ExpectSubStringMatch("Return to Vehicle Menu", message);
}

///////////////////////////////////////////////////////////////////////////////
void ManageOptionLaunchesEnhanceSelector()
{
    navigateToVehicleMenu();
    string wagonOption = findOptionByText("Manage Wagon");
    resetPlayerMessages();
    command(wagonOption, Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Vehicle Enhancement", message);
    ExpectSubStringMatch("Return to Vehicle Menu", message);
}

///////////////////////////////////////////////////////////////////////////////
void VehicleCommittedToPendingJourneyCannotBeSold()
{
    Player->setCurrentLocation("eledhel");
    object handcart = getFirstVehicleOfType("handcart");
    object wagon = getFirstVehicleOfType("wagon");
    object vehicleManagement = getService("vehicleManagement");
    int vehicleIndex = member(Player->getVehicles(), handcart);
    handcart->takeDamage(1);
    int structureBeforeDeparture = handcart->getCurrentStructure();
    int cashBeforeDeparture = Player->getCash();
    handcart->addCargo("grain", 1);
    Player->setTravelJourneyState(([
        "request id": "journey-vehicle-lock",
        "status": "departed",
        "origin": "eledhel",
        "destination": "Hillgarath",
        "route info": ([ "type": "overland", "days": 1, "danger": 100 ]),
        "vehicle id": sprintf("vehicle-%d", vehicleIndex),
        "travel cost": 50
    ]));

    ExpectTrue(getService("travel")->isVehicleOnPendingJourney(Player,
        handcart));
    ExpectFalse(Player->removeVehicle(handcart));
    ExpectFalse(Player->removeVehicle(wagon));
    ExpectFalse(vehicleManagement->discardVehicleCargo(Player, handcart,
        "eledhel", "grain", 1));
    ExpectEq(1, handcart->getCargoQuantity("grain"));
    ExpectTrue(getService("travel")->getJourneyVehicle(Player,
        "journey-vehicle-lock") == handcart);
    ExpectFalse(vehicleManagement->repairVehicle(Player, handcart,
        "eledhel"));
    ExpectEq(structureBeforeDeparture, handcart->getCurrentStructure());
    ExpectEq(cashBeforeDeparture, Player->getCash());
    ExpectTrue(member(Player->getVehicles(), handcart) >= 0);

    object restoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    restoredPlayer->restoreTraderForTest(Player->snapshotTraderForTest());
    object restoredVehicle = getService("travel")->getJourneyVehicle(
        restoredPlayer, "journey-vehicle-lock");
    ExpectTrue(objectp(restoredVehicle));
    if (objectp(restoredVehicle))
    {
        ExpectEq("handcart", restoredVehicle->query("vehicle type"));
    }
    destruct(restoredPlayer);

    navigateToVehicleMenu();
    string sellOption = findOptionByText("Sell Handcart");
    ExpectTrue(sellOption != "0");
    command(sellOption, Player);

    ExpectEq(cashBeforeDeparture, Player->getCash());
    ExpectTrue(member(Player->getVehicles(), handcart) >= 0);
}

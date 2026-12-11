//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({ "hasValidCurrentPort", "hasUsableStarterVehicle" });
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player.Name("testtrader");
    Player.addCommands();
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Player))
    {
        destruct(Player);
    }
}

/////////////////////////////////////////////////////////////////////////////
private int hasValidCurrentPort()
{
    int result = 0;
    string location = Player->getCurrentLocation();
    object *ports = getService("trading")->getAvailablePorts();

    foreach (object port in ports)
    {
        if (objectp(port) && port->getPortName() == location)
        {
            result = 1;
        }
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
private int hasUsableStarterVehicle()
{
    int result = 0;
    object *vehicles = Player->getVehicles();

    if (sizeof(vehicles) == 1)
    {
        object vehicle = vehicles[0];
        result = vehicle->getCapacity() > 0 &&
            getService("vehicle")->vehicleIsTradeCapable(vehicle);
    }
    return result;
}

/////////////////////////////////////////////////////////////////////////////
void FirstTradingCommandPromptsBeforeOpeningTheTradingMenu()
{
    ExpectEq(0, sizeof(Player->getVehicles()));
    ExpectEq("", Player->getCurrentLocation());

    command("trading", Player);

    string message = implode(Player->caughtMessages(), "\n");
    ExpectSubStringMatch("Choose a starting package", message);
    ExpectFalse(sizeof(regexp(({ message }), "Main Trading Menu")) > 0);
    ExpectEq(0, Player->getCash());
    ExpectEq(0, sizeof(Player->getVehicles()));
    ExpectEq("", Player->getCurrentLocation());
}

/////////////////////////////////////////////////////////////////////////////
void WorkingCapitalChoiceCreatesAUsableTraderAtAValidPort()
{
    command("trading", Player);
    command("1", Player);

    mapping tradingData = getService("trading")->getTradingData(Player);
    ExpectEq(1, Player->getStartingChoice());
    ExpectEq(1, tradingData["starting choice"]);
    ExpectEq(400, Player->getCash());
    ExpectEq(5000, Player->getDebt());
    ExpectTrue(sizeof(Player->getCurrentLocation()) > 0);
    ExpectTrue(hasValidCurrentPort());
    ExpectTrue(hasUsableStarterVehicle());
    ExpectEq(Player->getCurrentLocation(),
        Player->getVehicles()[0]->getLocation());
    ExpectSubStringMatch("Main Trading Menu",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void DebtFreeChoiceCreatesAUsableTraderAtAValidPort()
{
    command("trading", Player);
    command("2", Player);

    mapping tradingData = getService("trading")->getTradingData(Player);
    ExpectEq(2, Player->getStartingChoice());
    ExpectEq(2, tradingData["starting choice"]);
    ExpectEq(0, Player->getCash());
    ExpectEq(0, Player->getDebt());
    ExpectTrue(sizeof(Player->getCurrentLocation()) > 0);
    ExpectTrue(hasValidCurrentPort());
    ExpectTrue(hasUsableStarterVehicle());
    ExpectEq(Player->getCurrentLocation(),
        Player->getVehicles()[0]->getLocation());
}

/////////////////////////////////////////////////////////////////////////////
void ReenteringTradingPreservesExistingCompanyState()
{
    command("trading", Player);
    command("2", Player);

    object vehicle = Player->getVehicles()[0];
    getService("trading")->borrowMoney(Player, 500);
    Player->addCash(75);
    Player->setCurrentLocation("Hillgarath");
    vehicle->setLocation("Hillgarath");
    Player->resetCatchList();

    command("trading", Player);

    string message = implode(Player->caughtMessages(), "\n");
    mapping tradingData = getService("trading")->getTradingData(Player);
    ExpectSubStringMatch("Main Trading Menu", message);
    ExpectFalse(sizeof(regexp(({ message }), "Choose a starting package")) > 0);
    ExpectEq(575, Player->getCash());
    ExpectEq(500, Player->getDebt());
    ExpectEq(2, tradingData["starting choice"]);
    ExpectEq("Hillgarath", Player->getCurrentLocation());
    ExpectEq(1, sizeof(Player->getVehicles()));
    ExpectTrue(Player->getVehicles()[0] == vehicle);
    ExpectEq("Hillgarath", vehicle->getLocation());
}


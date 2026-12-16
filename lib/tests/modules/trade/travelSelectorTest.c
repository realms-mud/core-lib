//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object TravelSelector;
object MockPort;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "resetPlayerMessages",
        "findOptionByText",
        "setupPlayerForTravel"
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
public void onSelectorAborted(object caller)
{
    if (objectp(caller))
    {
        caller->cleanUp();
    }
}

/////////////////////////////////////////////////////////////////////////////
private void setupPlayerForTravel()
{
    Player->initializeTrader();
    Player->addCash(5000);
    Player->setCurrentLocation("Eledhel");

    object wagon = Player->addVehicle("wagon", "Eledhel");
    if (objectp(wagon))
    {
        object vehicleService = getService("vehicle");
        mapping blueprint = vehicleService->queryVehicleBlueprint("wagon");
        wagon->initializeVehicle(blueprint);
        wagon->addCargo("grain", 3);
    }
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("traveltest%d%d", time(),
        random(1000000000)));
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");

    MockPort = clone_object(
        "/lib/tests/support/environment/mockTradePort.c");
    MockPort->setPortName("Eledhel");
    MockPort->setPortAnchor(
        "/lib/tests/support/environment/mockTradePort.c");
    MockPort->addTradeRoute("overland", "Ethyl-Tirath", 5);
    MockPort->addTradeRoute("maritime", "Eledhel", 3);

    setupPlayerForTravel();

    TravelSelector = clone_object(
        "/lib/modules/domains/trading/selectors/travelSelector.c");
    TravelSelector->setPort(MockPort);
    move_object(TravelSelector, Player);
    TravelSelector->registerEvent(this_object());
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(TravelSelector))
    {
        destruct(TravelSelector);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(MockPort))
    {
        destruct(MockPort);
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
void TravelSelectorDisplaysAvailableRoutes()
{
    resetPlayerMessages();
    TravelSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Travel Planning", message);
    ExpectSubStringMatch("Ethyl-Tirath.*overland", message);
    ExpectSubStringMatch("Eledhel.*maritime", message);
    ExpectSubStringMatch("Return to Previous Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void RoutesShowDestinations()
{
    resetPlayerMessages();
    TravelSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Ethyl-Tirath", message);
    ExpectSubStringMatch("Eledhel", message);
}

/////////////////////////////////////////////////////////////////////////////
void ChoosingDestinationOpensConfirmation()
{
    resetPlayerMessages();
    TravelSelector->initiateSelector(Player);
    string option = findOptionByText("Ethyl-Tirath");
    resetPlayerMessages();
    command(option, Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Travel Confirmation", message);
    ExpectSubStringMatch("Ethyl-Tirath", message);
    ExpectSubStringMatch("Confirm Travel", message);
    ExpectSubStringMatch("Cancel", message);
}

/////////////////////////////////////////////////////////////////////////////
void DirectDestinationOpensConfirmation()
{
    TravelSelector->setDestination("Ethyl-Tirath");
    resetPlayerMessages();
    TravelSelector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Travel Confirmation", message);
    ExpectSubStringMatch("Ethyl-Tirath", message);
    ExpectSubStringMatch("Confirm Travel", message);
}

/////////////////////////////////////////////////////////////////////////////
void TravelCommandDestinationOpensConfirmation()
{
    move_object(Player, MockPort);
    resetPlayerMessages();
    command("travel Ethyl-Tirath", Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Travel Confirmation", message);
    ExpectSubStringMatch("Ethyl-Tirath", message);
    ExpectSubStringMatch("Confirm Travel", message);
}

/////////////////////////////////////////////////////////////////////////////
void ExitReturnsToPreviousMenu()
{
    resetPlayerMessages();
    TravelSelector->initiateSelector(Player);
    string option = findOptionByText("Return to Previous Menu");
    command(option, Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Return to Previous Menu", message);
}

/////////////////////////////////////////////////////////////////////////////
void ConfirmTravelChargesAndLeavesJourneyPending()
{
    int initialCash = Player->getCash();
    resetPlayerMessages();
    TravelSelector->initiateSelector(Player);
    string ethylOption = findOptionByText("Ethyl-Tirath");
    resetPlayerMessages();
    command(ethylOption, Player);

    string confirmOption = findOptionByText("Confirm Travel");
    resetPlayerMessages();
    command(confirmOption, Player);

    ExpectTrue(Player->getCash() < initialCash,
        "Cash should be deducted after travel");
    ExpectEq("Eledhel", Player->getCurrentLocation(),
        "A five-day journey must not move the player immediately");
    ExpectTrue(sizeof(getService("travel")->getPendingJourney(Player)) > 0,
        "The journey should remain pending until its arrival time");
    ExpectTrue(sizeof(Player->getVehiclesAtLocation("Eledhel")) > 0,
        "The vehicle should remain at the origin while travel is pending");
}

/////////////////////////////////////////////////////////////////////////////
void VehicleCargoSurvivesTravel()
{
    resetPlayerMessages();
    TravelSelector->initiateSelector(Player);
    string ethylOption = findOptionByText("Ethyl-Tirath");
    resetPlayerMessages();
    command(ethylOption, Player);

    string confirmOption = findOptionByText("Confirm Travel");
    resetPlayerMessages();
    command(confirmOption, Player);

    object *vehicles = Player->getVehiclesAtLocation("Eledhel");
    ExpectTrue(sizeof(vehicles) > 0,
        "The vehicle should remain at the origin during its journey");
    if (sizeof(vehicles))
    {
        ExpectEq(3, vehicles[0]->getCargoQuantity("grain"),
            "Pending travel must not change cargo before an encounter");
    }
}

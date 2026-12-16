//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;
object ContractPort;
object Wagon;
object RestoredPlayer;
object TradingSelector;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "resetPlayerMessages",
        "findOptionByText",
        "findOptionByTextFor",
        "resumePendingJourneyFor",
        "setupPlayerForTravel",
        "createConfirmSelector",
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
private void setupPlayerForTravel()
{
    Player->initializeTrader();
    Player->addCash(5000);
    Player->setCurrentLocation("eledhel");

    Wagon = Player->addVehicle("wagon", "eledhel");
    if (objectp(Wagon))
    {
        object vehicleService = getService("vehicle");
        mapping blueprint =
            vehicleService->queryVehicleBlueprint("wagon");
        Wagon->initializeVehicle(blueprint);
        Wagon->addCargo("grain", 3);
    }
}

/////////////////////////////////////////////////////////////////////////////
private void createConfirmSelector(string destination,
    mapping routeInfo, int travelCost)
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    Selector->setDestination(destination);
    Selector->setRouteInfo(routeInfo);
    Selector->setTravelCost(travelCost);
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
}

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("confirmtest%d%d", time(),
        random(1000000000)));
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Player->addPlayerHolding("eledhel trading post");

    setupPlayerForTravel();
}

/////////////////////////////////////////////////////////////////////////////
void CleanUp()
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    if (objectp(ContractPort))
    {
        destruct(ContractPort);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
    if (objectp(TradingSelector))
    {
        destruct(TradingSelector);
    }
    if (objectp(RestoredPlayer))
    {
        destruct(RestoredPlayer);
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
private string findOptionByTextFor(object user, string searchText)
{
    string result = "0";
    string message = user->caughtMessage();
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
private string findOptionByText(string searchText)
{
    return findOptionByTextFor(Player, searchText);
}

/////////////////////////////////////////////////////////////////////////////
private void resumePendingJourneyFor(object user)
{
    TradingSelector = clone_object(
        "/lib/modules/domains/trading/selectors/tradingSelector.c");
    move_object(TradingSelector, user);
    TradingSelector->registerEvent(this_object());

    if (function_exists("resetCatchList", user))
    {
        user->resetCatchList();
    }
    TradingSelector->initiateSelector(user);

    string resumeOption =
        findOptionByTextFor(user, "Resume Pending Journey");
    if (to_int(resumeOption) > 0)
    {
        command(resumeOption, user);
    }

    resumeOption = findOptionByTextFor(user, "Resume Pending Journey");
    if (to_int(resumeOption) > 0)
    {
        command(resumeOption, user);
    }
}

/////////////////////////////////////////////////////////////////////////////
void ConfirmSelectorShowsDestinationAndCost()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 5,
        "danger": 20
    ]), 250);
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Travel Confirmation", message);
    ExpectSubStringMatch("Hillgarath", message);
    ExpectSubStringMatch("250", message);
}

/////////////////////////////////////////////////////////////////////////////
void ConfirmSelectorShowsConfirmAndCancel()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 5,
        "danger": 20
    ]), 250);
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string message = Player->caughtMessage();
    ExpectSubStringMatch("Confirm Travel", message);
    ExpectSubStringMatch("Cancel", message);
}

/////////////////////////////////////////////////////////////////////////////
void TravelJourneyCreationAndSnapshotValidationEnforceEventRoutes()
{
    object travel = getService("travel");
    mapping pirates = ([
        "type": "pirates",
        "damage": 0,
        "loot": 0,
        "bribe cost": 100
    ]);
    mapping bandits = ([
        "type": "bandits",
        "damage": 0,
        "loot": 0,
        "bribe cost": 100
    ]);
    mapping routeInfo = ([
        "type": "overland",
        "days": 1,
        "danger": 20
    ]);

    ExpectFalse(travel->beginJourney(Player, "invalid-pirates-land",
        "eledhel", "Hillgarath", routeInfo, 0, Wagon, pirates),
        "Journey creation must reject pirates on overland routes");
    routeInfo["type"] = "maritime";
    ExpectFalse(travel->beginJourney(Player, "invalid-bandits-sea",
        "eledhel", "Ethyl-Tirath", routeInfo, 0, Wagon, bandits),
        "Journey creation must reject bandits on maritime routes");

    string *routeTypes = ({ "maritime", "river", "overland" });
    mapping *events = ({ pirates, bandits, bandits });
    for (int index = 0; index < sizeof(routeTypes); index++)
    {
        routeInfo["type"] = routeTypes[index];
        string destination = routeTypes[index] == "maritime" ?
            "Ethyl-Tirath" : "Hillgarath";
        string requestId = sprintf("valid-travel-event-%d-%d",
            time(), index);
        ExpectTrue(travel->beginJourney(Player, requestId, "eledhel",
            destination, routeInfo, 0, Wagon, events[index]),
            sprintf("The %s event should be valid on a %s route",
                events[index]["type"], routeTypes[index]));

        mapping journey = travel->getPendingJourney(Player);
        mapping vehicleIds = ([ journey["vehicle id"]: Wagon ]);
        ExpectTrue(travel->validJourney(journey, vehicleIds),
            "A valid generated travel event must pass snapshot validation");

        if (events[index]["type"] == "pirates")
        {
            journey["route info"]["type"] = "overland";
        }
        else
        {
            journey["route info"]["type"] = "maritime";
        }
        ExpectFalse(travel->validJourney(journey, vehicleIds),
            "Snapshot validation must reject an ineligible route/event pair");
        Player->setTravelJourneyState(([]));
    }
}

/////////////////////////////////////////////////////////////////////////////
void EledhelEthylRouteRequiresAMaritimeVessel()
{
    object port = getService("trading")->getPort("Eledhel");
    mapping routeInfo = port->getTradeRoutes()["Ethyl-Tirath"];
    ExpectEq("maritime", routeInfo["type"]);

    object ship = Player->addVehicle("picard", "eledhel");
    mapping blueprint =
        getService("vehicle")->queryVehicleBlueprint("picard");
    ship->initializeVehicle(blueprint);

    createConfirmSelector("Ethyl-Tirath", routeInfo, 250);
    Selector->initiateSelector(Player);
    string message = Player->caughtMessage();
    ExpectSubStringMatch("Picard", message);
    ExpectFalse(sizeof(regexp(({ message }), "Wagon")),
        "An overland wagon cannot be selected for the maritime leg");

    command(findOptionByText("Confirm Travel"), Player);
    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectEq(ship, getService("travel")->getJourneyVehicle(Player,
        journey["request id"]));
    ExpectEq("eledhel", Player->getCurrentLocation(),
        "The ship remains at its origin until the journey completes");
}

/////////////////////////////////////////////////////////////////////////////
void AuthoredMaritimeRouteCanDeliverItsDestinationContract()
{
    object tradingService = getService("trading");
    object sourcePort = tradingService->getPort("Eledhel");
    object destinationPort = tradingService->getPort("Ethyl-Tirath");
    object ship = Player->addVehicle("picard", "eledhel");
    mapping blueprint =
        getService("vehicle")->queryVehicleBlueprint("picard");
    ship->initializeVehicle(blueprint);

    string contractId = "eledhel-ethyl-metal-delivery";
    string cargo = "/lib/instances/items/materials/metal/iron.c";
    sourcePort->addContract(contractId, ([
        "description": "Deliver iron to Ethyl-Tirath",
        "destination": "Ethyl-Tirath",
        "deadline": tradingService->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 1
    ]));
    ExpectTrue(tradingService->acceptContract(Player, "Eledhel",
        contractId));
    ExpectTrue(Player->assignVehicleToTradeRun(contractId, ship));
    ExpectTrue(ship->addCargo(cargo, 1));
    ExpectTrue(Player->has("trader"),
        "The contract delivery owner must have initialized trading state");
    mapping contractsBeforeTravel = Player->getActiveContracts();
    ExpectTrue(mappingp(contractsBeforeTravel));
    ExpectTrue(member(contractsBeforeTravel, contractId));

    int startingCash = Player->getCash();
    mapping routeInfo =
        sourcePort->getTradeRoutes()["Ethyl-Tirath"] + ([]);
    routeInfo["days"] = 0;
    routeInfo["danger"] = 0;
    createConfirmSelector("Ethyl-Tirath", routeInfo, 250);
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);

    ExpectEq("Ethyl-Tirath", Player->getCurrentLocation());
    ExpectEq(destinationPort, environment(Player),
        "Arrival should move the player into the authored destination port");
    ExpectEq("Ethyl-Tirath", ship->getLocation());
    ExpectTrue(member(tradingService->getAvailablePorts(), sourcePort) > -1,
        "The accepted source port must remain registered for delivery");
    ExpectTrue(sourcePort->hasAcceptedContract(Player->RealName(),
        contractId));
    ExpectEq(ship, Player->getVehicleForTradeRun(contractId));
    mapping contractsAtDestination = Player->getActiveContracts();
    ExpectTrue(mappingp(contractsAtDestination));
    ExpectFalse(member(contractsAtDestination, contractId),
        "Arrival should complete the destination contract");
    ExpectEq(0, ship->getCargoQuantity(cargo));
    ExpectEq(startingCash - 250 + 100, Player->getCash(),
        "Arrival should pay the contract reward after travel cost");
}

/////////////////////////////////////////////////////////////////////////////
void ConfirmingTravelDeductsCash()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 5,
        "danger": 0
    ]), 250);
    int initialCash = Player->getCash();

    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string confirmOption = findOptionByText("Confirm Travel");
    ExpectTrue(confirmOption != "0",
        "Confirm option should be available");

    resetPlayerMessages();
    command(confirmOption, Player);

    ExpectTrue(Player->getCash() < initialCash,
        "Cash should be deducted after travel");
}

/////////////////////////////////////////////////////////////////////////////
void ConfirmingTravelUpdatesLocation()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 0
    ]), 250);

    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string confirmOption = findOptionByText("Confirm Travel");
    if (confirmOption != "0")
    {
        command(confirmOption, Player);

        ExpectEq("Hillgarath", Player->getCurrentLocation(),
            "Player location should update to destination");
    }
}

/////////////////////////////////////////////////////////////////////////////
void ConfirmingTravelMovesVehicle()
{
    int initialAtEledhel =
        sizeof(Player->getVehiclesAtLocation("eledhel"));
    ExpectTrue(initialAtEledhel > 0,
        "Should have vehicles at eledhel before travel");

    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 0
    ]), 250);

    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string confirmOption = findOptionByText("Confirm Travel");
    if (confirmOption != "0")
    {
        command(confirmOption, Player);

        ExpectTrue(
            sizeof(Player->getVehiclesAtLocation("Hillgarath")) > 0,
            "Vehicle should be at destination after travel");
    }
}

/////////////////////////////////////////////////////////////////////////////
void CancellingTravelDoesNotDeductCash()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 5,
        "danger": 20
    ]), 250);
    int initialCash = Player->getCash();

    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string cancelOption = findOptionByText("Cancel");
    command(cancelOption, Player);

    ExpectEq(initialCash, Player->getCash(),
        "Cash should not change after cancel");
    ExpectEq("eledhel", Player->getCurrentLocation(),
        "Location should not change after cancel");
}

/////////////////////////////////////////////////////////////////////////////
void SelectedCompatibleVehicleSurvivesRedrawAndConfirmation()
{
    object wagon = Player->getVehiclesAtLocation("eledhel")[0];
    object coveredWagon = Player->addVehicle("covered wagon", "eledhel");
    object vehicleService = getService("vehicle");
    mapping blueprint =
        vehicleService->queryVehicleBlueprint("covered wagon");
    coveredWagon->initializeVehicle(blueprint);

    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 0
    ]), 250);
    resetPlayerMessages();
    Selector->initiateSelector(Player);

    string selectOption = findOptionByText("Select Covered Wagon");
    ExpectTrue(selectOption != "0",
        "The second compatible vehicle should be selectable");

    resetPlayerMessages();
    command(selectOption, Player);
    ExpectSubStringMatch("Vehicle: Covered Wagon",
        Player->caughtMessage());

    string confirmOption = findOptionByText("Confirm Travel");
    resetPlayerMessages();
    command(confirmOption, Player);

    ExpectEq("eledhel", wagon->getLocation(),
        "The unselected vehicle should remain at the departure location");
    ExpectEq("Hillgarath", coveredWagon->getLocation(),
        "The selected vehicle should travel to the destination");
}

/////////////////////////////////////////////////////////////////////////////
void ConfirmingTravelDoesNotAdvanceSharedCalendar()
{
    object environment = getService("environment");
    int initialTime = environment->currentTime();
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 5,
        "danger": 0
    ]), 250);
    Selector->initiateSelector(Player);

    string confirmOption = findOptionByText("Confirm Travel");
    command(confirmOption, Player);

    ExpectEq(initialTime, environment->currentTime(),
        "A private journey must not advance the shared calendar");
}

/////////////////////////////////////////////////////////////////////////////
void JourneyWaitsForItsTravelTimeAndResumesAfterRestore()
{
    object calendar = getService("environment");
    int startYear = calendar->currentYear();
    int startDay = calendar->currentDay();
    calendar->setDay(364);
    int startMinute = calendar->currentTime();
    int departureMinute = calendar->worldMinute();

    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 2,
        "danger": 0
    ]), 250);
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectEq(departureMinute + (2 * 1440), journey["arrival minute"]);
    ExpectEq("eledhel", Player->getCurrentLocation());
    ExpectEq("eledhel", Wagon->getLocation());
    ExpectSubStringMatch("still underway",
        implode(Player->caughtMessages(), "\n"));

    Player->setCurrentLocation("Hillgarath");
    Wagon->setLocation("Hillgarath");
    ExpectFalse(getService("travel")->completeJourney(Player,
        journey["request id"], 1));
    Player->setCurrentLocation("eledhel");
    Wagon->setLocation("eledhel");

    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer->Name(sprintf("delayedtravel%d%d", time(),
        random(1000000000)));
    RestoredPlayer->addCommands();
    RestoredPlayer->colorConfiguration("none");
    RestoredPlayer->charsetConfiguration("ascii");
    RestoredPlayer->restoreTraderForTest(
        Player->snapshotTraderForTest());
    object restoredVehicle = getService("travel")->getJourneyVehicle(
        RestoredPlayer, journey["request id"]);

    RestoredPlayer->setCurrentLocation("Hillgarath");
    restoredVehicle->setLocation("Hillgarath");
    ExpectFalse(getService("travel")->completeJourney(RestoredPlayer,
        journey["request id"], 1));
    RestoredPlayer->setCurrentLocation("eledhel");
    restoredVehicle->setLocation("eledhel");

    calendar->advanceTime(2 * 1440);
    ExpectEq(startYear + 1, calendar->currentYear());
    ExpectEq(1, calendar->currentDay());
    resumePendingJourneyFor(RestoredPlayer);

    ExpectEq("Hillgarath", RestoredPlayer->getCurrentLocation());
    ExpectEq("Hillgarath", restoredVehicle->getLocation());
    ExpectEq(([]), getService("travel")->getPendingJourney(RestoredPlayer));

    calendar->setYear(startYear);
    calendar->setDay(startDay);
    calendar->advanceTime(startMinute - calendar->currentTime());
}

/////////////////////////////////////////////////////////////////////////////
void ConfirmRejectsVehicleMovedAfterQuote()
{
    object wagon = Player->getVehiclesAtLocation("eledhel")[0];
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 5,
        "danger": 0
    ]), 250);
    int initialCash = Player->getCash();
    Selector->initiateSelector(Player);

    string confirmOption = findOptionByText("Confirm Travel");
    wagon->setLocation("Other Port");
    resetPlayerMessages();
    command(confirmOption, Player);

    ExpectEq(initialCash, Player->getCash(),
        "A stale travel quote must not charge the player");
    ExpectEq("eledhel", Player->getCurrentLocation(),
        "A stale travel quote must not move the player");
    ExpectSubStringMatch("no longer at the departure port",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void DangerousJourneyMovesOnlyAfterTheEventIsResolved()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("flotsam");
    int initialCash = Player->getCash();
    Selector->initiateSelector(Player);

    command(findOptionByText("Confirm Travel"), Player);
    ExpectEq("eledhel", Player->getCurrentLocation(),
        "A dangerous journey should remain at its origin during the event");
    ExpectEq("eledhel", Wagon->getLocation(),
        "The vehicle should remain at its origin during the event");
    ExpectEq(initialCash - 250, Player->getCash(),
        "The journey cost should be charged when departure is committed");

    command(findOptionByText("Continue Journey"), Player);
    ExpectEq("Hillgarath", Player->getCurrentLocation(),
        "Resolving a continuing journey should move the player");
    ExpectEq("Hillgarath", Wagon->getLocation(),
        "Resolving a continuing journey should move the selected vehicle");
    ExpectTrue(Player->getCash() > initialCash - 250,
        "The flotsam reward should be granted when the event resolves");
}

/////////////////////////////////////////////////////////////////////////////
void PendingEncounterResumesFromTraderSnapshotWithoutRerolling()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("flotsam");
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);

    mapping savedJourney = getService("travel")->getPendingJourney(Player);
    mapping savedEvent = savedJourney["event data"];
    ExpectEq("encounter", savedJourney["status"]);
    ExpectTrue(savedEvent["loot"] >= 50 && savedEvent["loot"] < 200);

    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer->Name(sprintf("resumedtravel%d%d", time(),
        random(1000000000)));
    RestoredPlayer->addCommands();
    RestoredPlayer->colorConfiguration("none");
    RestoredPlayer->charsetConfiguration("ascii");
    RestoredPlayer->restoreTraderForTest(
        Player->snapshotTraderForTest());
    object restoredVehicle = getService("travel")->getJourneyVehicle(
        RestoredPlayer, savedJourney["request id"]);

    TradingSelector = clone_object(
        "/lib/modules/domains/trading/selectors/tradingSelector.c");
    move_object(TradingSelector, RestoredPlayer);
    TradingSelector->registerEvent(this_object());
    TradingSelector->initiateSelector(RestoredPlayer);
    command(findOptionByTextFor(RestoredPlayer,
        "Resume Pending Journey"), RestoredPlayer);
    command(findOptionByTextFor(RestoredPlayer,
        "Resume Pending Journey"), RestoredPlayer);
    command(findOptionByTextFor(RestoredPlayer,
        "Continue Journey"), RestoredPlayer);

    ExpectEq("Hillgarath", RestoredPlayer->getCurrentLocation());
    ExpectEq("Hillgarath", restoredVehicle->getLocation());
    ExpectEq(4750 + savedEvent["loot"], RestoredPlayer->getCash());
    ExpectEq(([]), getService("travel")->getPendingJourney(RestoredPlayer));
}

/////////////////////////////////////////////////////////////////////////////
void CommittedCombatResultReconcilesAfterRestoreWithoutRepeating()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 2,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("bandits");
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    int startingStructure = Wagon->getCurrentStructure();
    mapping result = ([
        "order": "guard",
        "rolls": ([
            "enemy power": 0,
            "guard bonus": 3
        ]),
        "damage": 5,
        "structure after": startingStructure - 5,
        "cargo item": "grain",
        "cargo after": 2,
        "continues": 1,
        "outcome": "guarded",
        "loot": 0
    ]);

    ExpectEq(1, getService("travel")->commitJourneyEncounterResult(Player,
        journey["request id"], "bandits", "guard", result));
    ExpectEq(startingStructure, Wagon->getCurrentStructure(),
        "The result is persisted before any vehicle effect is applied");
    ExpectEq(3, Wagon->getCargoQuantity("grain"));

    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer->Name(sprintf("restoredcombattravel%d%d", time(),
        random(1000000000)));
    RestoredPlayer->addCommands();
    RestoredPlayer->colorConfiguration("none");
    RestoredPlayer->charsetConfiguration("ascii");
    RestoredPlayer->restoreTraderForTest(
        Player->snapshotTraderForTest());
    object restoredVehicle = getService("travel")->getJourneyVehicle(
        RestoredPlayer, journey["request id"]);

    resumePendingJourneyFor(RestoredPlayer);
    ExpectEq(startingStructure - 5,
        restoredVehicle->getCurrentStructure(),
        "Resuming reconciles the committed damage after restore");
    ExpectEq(2, restoredVehicle->getCargoQuantity("grain"),
        "Resuming reconciles the committed cargo loss after restore");

    ExpectEq(1, getService("travel")->applyJourneyEncounterResult(
        RestoredPlayer, journey["request id"]));
    ExpectEq(1, getService("travel")->applyJourneyEncounterResult(
        RestoredPlayer, journey["request id"]));
    ExpectEq(startingStructure - 5,
        restoredVehicle->getCurrentStructure(),
        "Retrying a committed result must not apply damage twice");
    ExpectEq(2, restoredVehicle->getCargoQuantity("grain"),
        "Retrying a committed result must not remove cargo twice");
}

/////////////////////////////////////////////////////////////////////////////
void SurrenderResultReconcilesAfterRestoreExactlyOnce()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 2,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("bandits");
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    string requestId = journey["request id"];
    mapping offer = getService("travel")->getTravelEncounterSurrenderCargo(
        Player, Wagon, requestId);
    string cargoItem = mappingp(offer) && sizeof(offer) ?
        offer["item"] : "grain";
    int startingCargo = Wagon->getCargoQuantity(cargoItem);
    int startingStructure = Wagon->getCurrentStructure();
    int enemyStrength = 3 + journey["route info"]["danger"] / 40;
    mapping result = ([
        "order": "surrender",
        "round": 1,
        "rolls": ([ "cargo lost": 1 ]),
        "damage": 0,
        "structure after": startingStructure,
        "cargo item": cargoItem,
        "cargo after": startingCargo - 1,
        "cargo lost": 1,
        "continues": 1,
        "outcome": "surrendered",
        "enemy strength before": enemyStrength,
        "enemy strength after": enemyStrength,
        "loot": 0
    ]);

    ExpectTrue(sizeof(offer) > 0,
        "The persisted surrender result needs permitted cargo");
    ExpectEq(1, getService("travel")->commitJourneyEncounterResult(Player,
        requestId, "bandits", "surrender", result));
    ExpectEq(0, getService("travel")->commitJourneyEncounterResult(Player,
        requestId, "bandits", "surrender", result),
        "A surrendered result cannot be committed more than once");
    ExpectEq(startingCargo, Wagon->getCargoQuantity(cargoItem),
        "The committed result must not apply cargo loss before persistence");

    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer->Name(sprintf("restoredsurrender%d%d", time(),
        random(1000000000)));
    RestoredPlayer->addCommands();
    RestoredPlayer->colorConfiguration("none");
    RestoredPlayer->charsetConfiguration("ascii");
    RestoredPlayer->restoreTraderForTest(
        Player->snapshotTraderForTest());
    object restoredVehicle = getService("travel")->getJourneyVehicle(
        RestoredPlayer, requestId);

    ExpectTrue(objectp(restoredVehicle));
    resumePendingJourneyFor(RestoredPlayer);
    ExpectEq(startingCargo - 1,
        restoredVehicle->getCargoQuantity(cargoItem),
        "Reconnect applies the persisted surrender loss once");
    getService("travel")->applyJourneyEncounterResult(RestoredPlayer,
        requestId);
    getService("travel")->applyJourneyEncounterResult(RestoredPlayer,
        requestId);
    ExpectEq(startingCargo - 1,
        restoredVehicle->getCargoQuantity(cargoItem),
        "Replaying a surrendered encounter cannot remove cargo again");
    ExpectEq(startingStructure, restoredVehicle->getCurrentStructure(),
        "Surrender does not cause structural damage");
}

/////////////////////////////////////////////////////////////////////////////
void OngoingCombatRestoresAtTheNextPersistedRound()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("bandits");
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    int startingStructure = Wagon->getCurrentStructure();
    mapping result = ([
        "order": "guard",
        "round": 1,
        "rolls": ([ "enemy power": 0, "guard bonus": 3 ]),
        "damage": 1,
        "structure after": startingStructure - 1,
        "cargo item": "",
        "cargo after": 0,
        "continues": 1,
        "outcome": "guarded",
        "enemy strength before": 5,
        "enemy strength after": 4,
        "loot": 0
    ]);

    ExpectEq(1, getService("travel")->commitJourneyEncounterResult(Player,
        journey["request id"], "bandits", "guard", result));
    journey = getService("travel")->getPendingJourney(Player);
    ExpectTrue(getService("travel")->validJourney(journey,
        ([ journey["vehicle id"]: Wagon ])),
        "The committed encounter should remain a valid saved journey");
    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer->Name(sprintf("restoredongoingcombat%d%d", time(),
        random(1000000000)));
    RestoredPlayer->addCommands();
    RestoredPlayer->colorConfiguration("none");
    RestoredPlayer->charsetConfiguration("ascii");
    RestoredPlayer->restoreTraderForTest(
        Player->snapshotTraderForTest());
    object restoredVehicle = getService("travel")->getJourneyVehicle(
        RestoredPlayer, journey["request id"]);

    resumePendingJourneyFor(RestoredPlayer);

    journey = getService("travel")->getPendingJourney(RestoredPlayer);
    ExpectEq("encounter", journey["status"]);
    ExpectEq(2, journey["encounter round"]);
    ExpectEq(4, journey["enemy strength"]);
    ExpectEq(1, sizeof(journey["encounter rounds"]));
    ExpectEq(startingStructure - 1,
        restoredVehicle->getCurrentStructure(),
        "Restoring reconciles the first round exactly once");
    ExpectSubStringMatch("Combat round 2",
        implode(RestoredPlayer->caughtMessages(), "\n"));
    ExpectEq(0, getService("travel")->applyJourneyEncounterResult(
        RestoredPlayer, journey["request id"]),
        "A previous round cannot be replayed as the current encounter");

    string guardOption = findOptionByTextFor(RestoredPlayer, "Guard");
    ExpectTrue(guardOption != "0",
        "The resumed encounter must offer a legal tactical order");
    object eventSelector;
    foreach (object selector in all_inventory(RestoredPlayer))
    {
        if (program_name(selector) ==
            "/lib/modules/domains/trading/selectors/travelEventSelector.c")
        {
            eventSelector = selector;
        }
    }
    ExpectTrue(objectp(eventSelector),
        "The resumed encounter selector should be available for the test.");
    if (objectp(eventSelector))
    {
        eventSelector->setEncounterRollsForTesting(([
            "enemy power": 0
        ]));
    }
    command(guardOption, RestoredPlayer);

    journey = getService("travel")->getPendingJourney(RestoredPlayer);
    ExpectEq("encounter", journey["status"]);
    ExpectEq(3, journey["encounter round"]);
    ExpectEq(2, sizeof(journey["encounter rounds"]),
        "One selected order must resolve exactly one new round");
    mapping secondRound = journey["encounter rounds"][1];
    ExpectEq(2, secondRound["round"]);
    ExpectEq("guard", secondRound["order"]);
    ExpectEq(4, secondRound["enemy strength before"]);
    ExpectEq(3, secondRound["enemy strength after"]);
    ExpectEq(startingStructure - 1 - secondRound["damage"],
        restoredVehicle->getCurrentStructure(),
        "Resuming and choosing an order must not reapply round one");
}

/////////////////////////////////////////////////////////////////////////////
void PlayerCombatOrderAppliesExactlyOnceThroughArrival()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("bandits");
    Selector->setEncounterRollsForTesting(([
        "enemy power": 0,
        "attack": 0,
        "enemy defense": 0
    ]));
    int startingStructure = Wagon->getCurrentStructure();
    int startingCash = Player->getCash();
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);
    command(findOptionByText("Engage"), Player);

    mapping snapshot = Player->snapshotTraderForTest();
    mapping savedTrader = snapshot["trader"];
    mapping journey = savedTrader["company"]["journey"];
    int rounds = sizeof(journey["encounter rounds"]);
    int totalDamage = 0;
    foreach (mapping roundResult in journey["encounter rounds"])
    {
        totalDamage += roundResult["damage"];
    }
    while (journey["status"] == "encounter" && rounds < 10)
    {
        command("1", Player);
        snapshot = Player->snapshotTraderForTest();
        savedTrader = snapshot["trader"];
        journey = savedTrader["company"]["journey"];
        rounds = sizeof(journey["encounter rounds"]);
        totalDamage = 0;
        foreach (mapping roundResult in journey["encounter rounds"])
        {
            totalDamage += roundResult["damage"];
        }
    }

    mapping result = journey["encounter result"];
    ExpectEq("arrived", journey["status"]);
    ExpectTrue(rounds > 1, "Vehicle combat resolves across several rounds");
    ExpectEq(result["structure after"], Wagon->getCurrentStructure());
    ExpectEq(startingStructure - totalDamage,
        Wagon->getCurrentStructure(),
        "Completing arrival must not repeat the committed damage");
    ExpectEq(startingCash - 250, Player->getCash(),
        "Combat must not award unbudgeted loot");
    ExpectEq(([]), getService("travel")->getPendingJourney(Player));
}

/////////////////////////////////////////////////////////////////////////////
void ResolvedEncounterResumesArrivalWithoutRepeatingItsReward()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("flotsam");
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    int loot = journey["event data"]["loot"];
    Player->addCash(loot);
    ExpectEq(1, getService("travel")->recordJourneyEventResult(Player,
        journey["request id"], 1));

    RestoredPlayer =
        clone_object("/lib/tests/support/services/mockPlayer.c");
    RestoredPlayer->Name(sprintf("resumedresolvedtravel%d%d", time(),
        random(1000000000)));
    RestoredPlayer->addCommands();
    RestoredPlayer->colorConfiguration("none");
    RestoredPlayer->charsetConfiguration("ascii");
    RestoredPlayer->restoreTraderForTest(
        Player->snapshotTraderForTest());
    object restoredVehicle = getService("travel")->getJourneyVehicle(
        RestoredPlayer, journey["request id"]);

    resumePendingJourneyFor(RestoredPlayer);

    ExpectEq("Hillgarath", RestoredPlayer->getCurrentLocation());
    ExpectEq("Hillgarath", restoredVehicle->getLocation());
    ExpectEq(4750 + loot, RestoredPlayer->getCash());
    ExpectEq(([]), getService("travel")->getPendingJourney(RestoredPlayer));
}

/////////////////////////////////////////////////////////////////////////////
void DestroyedVehicleDoesNotArrive()
{
    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 5,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("storm");
    Wagon->takeDamage(Wagon->getMaxStructure() - 1);
    Selector->initiateSelector(Player);

    command(findOptionByText("Confirm Travel"), Player);
    ExpectEq("eledhel", Player->getCurrentLocation());
    ExpectEq("eledhel", Wagon->getLocation());

    command(findOptionByText("Continue Journey"), Player);
    ExpectTrue(Wagon->isDestroyed(),
        "The deterministic storm should destroy the nearly-destroyed vehicle");
    ExpectEq("eledhel", Player->getCurrentLocation(),
        "A destroyed vehicle must not arrive at the destination");
    ExpectEq("eledhel", Wagon->getLocation(),
        "A destroyed vehicle must remain at the journey origin");
}

/////////////////////////////////////////////////////////////////////////////
void FailedJourneyDoesNotDeliverContractCargo()
{
    string contractId = "failed_journey_delivery";
    string item = "/lib/instances/items/materials/metal/iron.c";
    ContractPort = clone_object("/lib/modules/domains/trading/tradingPort.c");
    ContractPort->setPortName("Failed Journey Source");
    ContractPort->addContract(contractId, ([
        "description": "Deliver iron",
        "destination": "Hillgarath",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 1
    ]));
    getService("trading")->registerPort(ContractPort);
    ExpectTrue(getService("trading")->acceptContract(Player,
        "Failed Journey Source", contractId));
    Player->assignVehicleToTradeRun(contractId, Wagon);
    Wagon->addCargo(item, 1);
    Wagon->takeDamage(Wagon->getMaxStructure() - 1);
    int initialCash = Player->getCash();

    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 5,
        "danger": 100
    ]), 250);
    Selector->setEventTypeForTesting("storm");
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);
    command(findOptionByText("Continue Journey"), Player);

    ExpectEq(initialCash - 250, Player->getCash(),
        "A failed journey must not pay the arrival reward");
    ExpectEq(1, Wagon->getCargoQuantity(item),
        "A failed journey must not deliver contract cargo");
    ExpectTrue(member(Player->getActiveContracts(), contractId),
        "A failed journey should leave its contract active");
}

/////////////////////////////////////////////////////////////////////////////
void ArrivalDeliversContractCargoAndPaysOnce()
{
    string contractId = "arrival_delivery";
    string item = "/lib/instances/items/materials/metal/iron.c";
    object vehicle = Player->getVehicles()[0];

    ContractPort = clone_object("/lib/modules/domains/trading/tradingPort.c");
    ContractPort->setPortName("Travel Contract Source");
    ContractPort->addContract(contractId, ([
        "description": "Deliver iron",
        "destination": "Hillgarath",
        "deadline": getService("trading")->generateDeadline(1000),
        "reward": 100,
        "item type": "metal",
        "quantity": 1
    ]));
    getService("trading")->registerPort(ContractPort);
    ExpectTrue(getService("trading")->acceptContract(Player,
        "Travel Contract Source", contractId));
    Player->assignVehicleToTradeRun(contractId, vehicle);
    vehicle->addCargo(item, 1);
    int startingCash = Player->getCash();

    createConfirmSelector("Hillgarath", ([
        "type": "overland",
        "days": 0,
        "danger": 0
    ]), 25);
    Selector->initiateSelector(Player);
    command(findOptionByText("Confirm Travel"), Player);

    ExpectEq("Hillgarath", Player->getCurrentLocation());
    ExpectEq(0, vehicle->getCargoQuantity(item),
        "Contract goods must be consumed by delivery");
    ExpectEq(startingCash - 25 + 100, Player->getCash(),
        "The contract reward is paid exactly once");
    ExpectFalse(member(Player->getActiveContracts(), contractId),
        "A fully delivered contract is removed from active contracts");
    ExpectSubStringMatch("Contract 'Deliver iron' completed",
        implode(Player->caughtMessages(), "\n"));
}

/////////////////////////////////////////////////////////////////////////////
void TravelConfirmationDispatchesAnApprovedSaleShipment()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    object ship = Player->addVehicle("picard", "eledhel");
    ship->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("picard"));
    ship->addCargo(oak, 3);

    createConfirmSelector("Ethyl-Tirath", ([
        "type": "maritime",
        "days": 1,
        "danger": 0
    ]), 0);
    Selector->initiateSelector(Player);
    string shipmentOption = findOptionByText("Ship 3 units");
    ExpectTrue(to_int(shipmentOption) > 0,
        "Supported destination goods can be dispatched as a shipment");
    command(shipmentOption, Player);
    ExpectSubStringMatch("Sale shipment", Player->caughtMessage());

    string clearOption = findOptionByText("Travel without a sale shipment");
    ExpectTrue(to_int(clearOption) > 0);
    command(clearOption, Player);
    ExpectSubStringMatch("Confirm Travel", Player->caughtMessage());
    shipmentOption = findOptionByText("Ship 3 units");
    command(shipmentOption, Player);

    string confirmOption = findOptionByText("Confirm Shipment");
    ExpectTrue(to_int(confirmOption) > 0);
    command(confirmOption, Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectEq(oak, journey["hauling order"]["item"]);
    ExpectEq(3, journey["hauling order"]["quantity"]);
    ExpectEq(0, journey["hauling order"]["reserve floor"]);
    ExpectTrue(journey["hauling order"]["minimum sell price"] > 0);
    ExpectEq("in transit", journey["hauling order"]["status"]);
    ExpectEq("eledhel", Player->getCurrentLocation(),
        "Shipment departure does not move the character");
    Player->setTravelJourneyState(([]));
    Player->removeVehicle(ship);
}

/////////////////////////////////////////////////////////////////////////////
void TravelConfirmationLoadsWarehouseStockIntoTheCommittedShipment()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    Player->setTravelJourneyState(([]));
    Player->setCurrentLocation("Eledhel");
    Player->addCash(1000);
    foreach (object vehicle in Player->getVehicles())
    {
        vehicle->setLocation("Other Port");
    }

    object ship = Player->addVehicle("picard", "Eledhel");
    ship->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("picard"));
    object warehouseService = getService("warehouse");
    ExpectTrue(warehouseService->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(warehouseService->storeInWarehouse(Player, oak, 3,
        "Eledhel"));

    createConfirmSelector("Ethyl-Tirath", ([
        "type": "maritime",
        "days": 1,
        "danger": 0
    ]), 0);
    Selector->initiateSelector(Player);
    string shipmentOption = findOptionByText("Load 3 units");
    ExpectTrue(to_int(shipmentOption) > 0,
        "Leased origin stock is offered when the destination buys it");
    command(shipmentOption, Player);
    command(findOptionByText("Confirm Shipment"), Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectEq(oak, journey["hauling order"]["item"]);
    ExpectEq(3, journey["hauling order"]["quantity"]);
    ExpectEq(0, journey["hauling order"]["reserve floor"]);
    ExpectEq(3, ship->getCargoQuantity(oak));
    ExpectEq(0, Player->getWarehouse("Eledhel")["inventory"][oak]);

    Player->setTravelJourneyState(([]));
    Player->removeVehicle(ship);
}

/////////////////////////////////////////////////////////////////////////////
void FailedShipmentSaveRestoresWarehouseStockAndVehicleCargo()
{
    string oak = "/lib/instances/items/materials/wood/oak.c";
    Player->setTravelJourneyState(([]));
    Player->setCurrentLocation("Eledhel");
    Player->addCash(1000);
    foreach (object vehicle in Player->getVehicles())
    {
        vehicle->setLocation("Other Port");
    }

    object ship = Player->addVehicle("picard", "Eledhel");
    ship->initializeVehicle(
        getService("vehicle")->queryVehicleBlueprint("picard"));
    object warehouseService = getService("warehouse");
    ExpectTrue(warehouseService->leaseWarehouse(Player, "Eledhel"));
    ExpectTrue(warehouseService->storeInWarehouse(Player, oak, 3,
        "Eledhel"));
    int originalCash = Player->getCash();

    createConfirmSelector("Ethyl-Tirath", ([
        "type": "maritime",
        "days": 1,
        "danger": 0
    ]), 0);
    Selector->initiateSelector(Player);
    command(findOptionByText("Load 3 units"), Player);
    Player->failTradingStatePersistenceForTest(1);
    command(findOptionByText("Confirm Shipment"), Player);

    ExpectEq(([]), getService("travel")->getPendingJourney(Player));
    ExpectEq(originalCash, Player->getCash());
    ExpectEq(0, ship->getCargoQuantity(oak));
    ExpectEq(3, Player->getWarehouse("Eledhel")["inventory"][oak]);

    Player->failTradingStatePersistenceForTest(0);
    Player->removeVehicle(ship);
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;
object OriginPort;
object Vehicle;
object BlockedOrigin;

/////////////////////////////////////////////////////////////////////////////
void Init()
{
    ignoreList += ({
        "onSelectorCompleted",
        "setupPlayer",
        "resumeJourney"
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
private void setupPlayer(string vehicleType)
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name(sprintf("arrivaltest%d%d", time(),
        random(1000000000)));
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Player->initializeTrader();
    Player->addCash(5000);
    Player->setCurrentLocation("Eledhel");

    Vehicle = Player->addVehicle(vehicleType, "Eledhel");
    mapping blueprint =
        getService("vehicle")->queryVehicleBlueprint(vehicleType);
    Vehicle->initializeVehicle(blueprint);

    OriginPort = load_object(
        "/lib/modules/domains/trading/ports/eledhel.c");
    move_object(Player, OriginPort);
}

/////////////////////////////////////////////////////////////////////////////
private void resumeJourney(string destination, string routeType,
    string vehicleType)
{
    setupPlayer(vehicleType);

    string anchor = "";
    if (destination == "Ethyl-Tirath")
    {
        object destinationPort = load_object(
            "/lib/modules/domains/trading/ports/ethyl-tirath.c");
        anchor = destinationPort->getPortAnchor();
    }

    mapping routeInfo = ([
        "type": routeType,
        "days": 0,
        "danger": 0,
        "destination anchor": anchor
    ]);
    string journeyId = sprintf("arrival-test-%d-%d", time(),
        random(1000000000));
    ExpectTrue(getService("travel")->beginJourney(Player, journeyId,
        "Eledhel",
        destination, routeInfo, 0, Vehicle, ([])));

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    Selector->setPendingJourney(
        getService("travel")->getPendingJourney(Player));
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
    Selector->initiateSelector(Player);
    command("1", Player);
}

/////////////////////////////////////////////////////////////////////////////
void EledhelEthylTirathArrivalMovesToTheAuthoredPort()
{
    object destination = load_object(
        "/lib/modules/domains/trading/ports/ethyl-tirath.c");

    resumeJourney("Ethyl-Tirath", "maritime", "caravel");

    ExpectEq(destination, environment(Player),
        "The player arrives in the authored Ethyl-Tirath port");
    ExpectEq("Ethyl-Tirath", Player->getCurrentLocation());
    ExpectEq("Ethyl-Tirath", Vehicle->getLocation());
    ExpectEq(0, sizeof(getService("travel")->getPendingJourney(Player)),
        "A completed journey is no longer pending");
}

/////////////////////////////////////////////////////////////////////////////
void MinlachArrivalUsesItsAuthoredPortAndReturnsToTheLandingBeach()
{
    setupPlayer("caravel");
    object destination = load_object(
        "/lib/modules/domains/trading/ports/minlach.c");
    mapping routeInfo = OriginPort->getTradeRoutes()["Minlach"] + ([]);
    routeInfo["days"] = 0;
    routeInfo["danger"] = 0;
    string journeyId = sprintf("arrival-minlach-%d-%d", time(),
        random(1000000000));
    ExpectTrue(getService("travel")->beginJourney(Player, journeyId,
        "Eledhel", "Minlach", routeInfo, 0, Vehicle, ([])));

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    Selector->setPendingJourney(
        getService("travel")->getPendingJourney(Player));
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
    Selector->initiateSelector(Player);
    command("1", Player);

    ExpectEq(destination, environment(Player));
    ExpectEq("Minlach", Player->getCurrentLocation());
    ExpectEq("Minlach", Vehicle->getLocation());

    command("south", Player);
    command("west", Player);
    command("south", Player);
    command("south", Player);
    command("south", Player);
    command("up", Player);
    ExpectEq(load_object("/areas/minlach/1x3.c"), environment(Player),
        "The landing beach connects to the authored Minlach town");

    command("down", Player);
    command("north", Player);
    command("north", Player);
    command("north", Player);
    command("east", Player);
    command("north", Player);
    ExpectEq(destination, environment(Player),
        "The town, shore path, and beach return to the authored port");
}

/////////////////////////////////////////////////////////////////////////////
void MinlachEthylTirathRouteArrivesAtItsAuthoredDestination()
{
    setupPlayer("caravel");
    object source = load_object(
        "/lib/modules/domains/trading/ports/minlach.c");
    object destination = load_object(
        "/lib/modules/domains/trading/ports/ethyl-tirath.c");
    Player->setCurrentLocation("Minlach");
    Vehicle->setLocation("Minlach");
    move_object(Player, source);

    mapping routeInfo = source->getTradeRoutes()["Ethyl-Tirath"] + ([]);
    routeInfo["days"] = 0;
    routeInfo["danger"] = 0;
    string journeyId = sprintf("arrival-minlach-ethyl-%d-%d", time(),
        random(1000000000));
    ExpectTrue(getService("travel")->beginJourney(Player, journeyId,
        "Minlach", "Ethyl-Tirath", routeInfo, 0, Vehicle, ([])));

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    Selector->setPendingJourney(
        getService("travel")->getPendingJourney(Player));
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
    Selector->initiateSelector(Player);
    command("1", Player);

    ExpectEq(destination, environment(Player));
    ExpectEq("Ethyl-Tirath", Player->getCurrentLocation());
    ExpectEq("Ethyl-Tirath", Vehicle->getLocation());
}

/////////////////////////////////////////////////////////////////////////////
void ArgalenDockConnectsToTheRegisteredPortByAuthoredExits()
{
    setupPlayer("caravel");
    object dock = load_object(
        "/areas/argalen-keep/patrol-coast/10x5.c");
    object port = load_object(
        "/lib/modules/domains/trading/ports/argalach-castle.c");
    move_object(Player, dock);

    command("west", Player);
    ExpectEq(port, environment(Player),
        "The coastal dock has a walkable exit into the authored port");
    command("east", Player);
    ExpectEq(dock, environment(Player),
        "The port returns to the authored coastal dock");
}

/////////////////////////////////////////////////////////////////////////////
void ArgalenMinlachRouteArrivesAtTheAuthoredMinlachPort()
{
    setupPlayer("caravel");
    object source = load_object(
        "/lib/modules/domains/trading/ports/argalach-castle.c");
    object destination = load_object(
        "/lib/modules/domains/trading/ports/minlach.c");
    Player->setCurrentLocation("argalach castle");
    Vehicle->setLocation("argalach castle");
    move_object(Player, source);

    mapping routeInfo = source->getTradeRoutes()["Minlach"] + ([]);
    routeInfo["days"] = 0;
    routeInfo["danger"] = 0;
    string journeyId = sprintf("arrival-argalen-minlach-%d-%d", time(),
        random(1000000000));
    ExpectTrue(getService("travel")->beginJourney(Player, journeyId,
        "argalach castle", "Minlach", routeInfo, 0, Vehicle, ([])));

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    Selector->setPendingJourney(
        getService("travel")->getPendingJourney(Player));
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
    Selector->initiateSelector(Player);
    command("1", Player);

    ExpectEq(destination, environment(Player));
    ExpectEq("Minlach", Player->getCurrentLocation());
    ExpectEq("Minlach", Vehicle->getLocation());
}

/////////////////////////////////////////////////////////////////////////////
void UnanchoredPortArrivalKeepsLegacyPhysicalLocation()
{
    resumeJourney("Fake Port", "maritime", "caravel");

    ExpectEq(OriginPort, environment(Player),
        "A port without an anchor does not move the player");
    ExpectEq("Fake Port", Player->getCurrentLocation());
    ExpectEq("Fake Port", Vehicle->getLocation());
    ExpectEq(0, sizeof(getService("travel")->getPendingJourney(Player)),
        "A completed journey is no longer pending");
}

/////////////////////////////////////////////////////////////////////////////
void DeniedAuthoredArrivalLeavesTheJourneyPending()
{
    setupPlayer("caravel");
    object destination = load_object(
        "/lib/modules/domains/trading/ports/ethyl-tirath.c");
    BlockedOrigin = clone_object(
        "/lib/tests/support/environment/blockedDepartureEnvironment.c");
    move_object(Player, BlockedOrigin);

    mapping routeInfo = ([
        "type": "maritime",
        "days": 0,
        "danger": 0,
        "destination anchor": destination->getPortAnchor()
    ]);
    string journeyId = sprintf("arrival-denied-%d-%d", time(),
        random(1000000000));
    ExpectTrue(getService("travel")->beginJourney(Player, journeyId,
        "Eledhel",
        "Ethyl-Tirath", routeInfo, 0, Vehicle, ([])));

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelConfirmSelector.c");
    Selector->setPendingJourney(
        getService("travel")->getPendingJourney(Player));
    move_object(Selector, Player);
    Selector->registerEvent(this_object());
    Selector->initiateSelector(Player);
    command("1", Player);

    mapping journey = getService("travel")->getPendingJourney(Player);
    ExpectEq("departed", journey["status"]);
    ExpectEq(BlockedOrigin, environment(Player),
        "A denied movement does not move the player");
    ExpectEq("Eledhel", Player->getCurrentLocation());
    ExpectEq("Eledhel", Vehicle->getLocation(),
        "A denied arrival does not move the vehicle");
    ExpectTrue(sizeof(journey),
        "The journey remains available for a later arrival retry");
}

void CleanUp()
{
    if (objectp(Selector))
    {
        destruct(Selector);
    }
    if (objectp(BlockedOrigin))
    {
        destruct(BlockedOrigin);
    }
    if (objectp(Player))
    {
        destruct(Player);
    }
}

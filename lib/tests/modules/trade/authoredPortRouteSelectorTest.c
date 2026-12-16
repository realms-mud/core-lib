//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/tests/framework/testFixture.c";

object Player;
object Selector;

/////////////////////////////////////////////////////////////////////////////
void Setup()
{
    Player = clone_object("/lib/tests/support/services/mockPlayer.c");
    Player->Name("authored-route-test");
    Player->addCommands();
    Player->colorConfiguration("none");
    Player->charsetConfiguration("ascii");
    Player->initializeTrader();
    Player->addCash(5000);
    Player->setCurrentLocation("Eledhel");

    Selector = clone_object(
        "/lib/modules/domains/trading/selectors/travelSelector.c");
    Selector->setPort(getService("trading")->getPort("Eledhel"));
    move_object(Selector, Player);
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
void MinlachIsAvailableFromEledhelTravelPlanning()
{
    Selector->initiateSelector(Player);
    ExpectSubStringMatch("Minlach \\(maritime route\\)",
        Player->caughtMessage());
}

/////////////////////////////////////////////////////////////////////////////
void ArgalenRoutesUseAtlasDistancesAndReciprocalPortAnchors()
{
    object trading = getService("trading");
    object argalenPort = trading->getPort("argalach castle");
    mapping argalenRoutes = argalenPort->getTradeRoutes();
    mapping eledhelRoutes = trading->getPort("Eledhel")->getTradeRoutes();
    mapping minlachRoutes = trading->getPort("Minlach")->getTradeRoutes();
    mapping ethylRoutes =
        trading->getPort("Ethyl-Tirath")->getTradeRoutes();

    ExpectEq(1, argalenRoutes["Eledhel"]["days"]);
    ExpectEq(3, argalenRoutes["Minlach"]["days"]);
    ExpectEq(6, argalenRoutes["Ethyl-Tirath"]["days"]);
    ExpectEq(argalenPort->getPortAnchor(),
        eledhelRoutes["argalach castle"]["destination anchor"]);
    ExpectEq(1, eledhelRoutes["argalach castle"]["days"]);
    ExpectEq(3, minlachRoutes["argalach castle"]["days"]);
    ExpectEq(6, ethylRoutes["argalach castle"]["days"]);

    Selector->setPort(argalenPort);
    Player->setCurrentLocation("argalach castle");
    Selector->initiateSelector(Player);
    string message = Player->caughtMessage();
    ExpectSubStringMatch("Eledhel \\(maritime route\\)", message);
    ExpectSubStringMatch("Minlach \\(maritime route\\)", message);
    ExpectSubStringMatch("Ethyl-Tirath \\(maritime route\\)", message);
}

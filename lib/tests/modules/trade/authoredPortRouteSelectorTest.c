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

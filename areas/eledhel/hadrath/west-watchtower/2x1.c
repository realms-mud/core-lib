//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("A cramped chamber with a cold beacon basket");
    addDecorator("ruined interior floor");
    addItem("/lib/environment/items/military/beacon.c", "east");
    addExit("north", "/areas/eledhel/hadrath/west-watchtower/2x0.c");
    addExit("west", "/areas/eledhel/hadrath/west-watchtower/1x1.c");
    addExit("south", "/areas/eledhel/hadrath/west-watchtower/2x2.c");
}

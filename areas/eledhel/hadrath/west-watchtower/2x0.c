//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The broken stairwell above the old watch room");
    addDecorator("ruined interior floor");
    addRandomCreature(({ "raven", "rat" }));
    addItem("/lib/environment/items/objects/stone-pile.c", "west");
    addExit("west", "/areas/eledhel/hadrath/west-watchtower/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/west-watchtower/2x1.c");
}

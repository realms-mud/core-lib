//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The south wall has a crack but no passage through");
    addDecorator("ruined interior floor");
    addRandomCreature(({ "rat", "raven" }));
    addItem("/lib/environment/items/objects/broken-latch.c", "east");
    addExit("north", "/areas/eledhel/hadrath/west-watchtower/2x1.c");
    addExit("west", "/areas/eledhel/hadrath/west-watchtower/1x2.c");
}

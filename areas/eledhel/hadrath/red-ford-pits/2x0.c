//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/mine.c");
    setShortDescription("A rust-stained seep gathers in a shallow sump");
    addDecorator("keep interior floor");
    addRandomCreature(({ "rat", "muskrat" }));
    addItem("/lib/environment/items/crafts/ore-pile.c", "east");
    addExit("west", "/areas/eledhel/hadrath/red-ford-pits/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/red-ford-pits/2x1.c");
}

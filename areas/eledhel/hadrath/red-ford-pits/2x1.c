//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/mine.c");
    setShortDescription("The lower dig has flooded over its broken props");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/crafts/mine-timber.c", "north");
    addRandomCreature(({ "rat", "muskrat" }));
    addExit("north", "/areas/eledhel/hadrath/red-ford-pits/2x0.c");
    addExit("west", "/areas/eledhel/hadrath/red-ford-pits/1x1.c");
}

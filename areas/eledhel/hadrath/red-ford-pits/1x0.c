//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/mine.c");
    setShortDescription("The first bog-iron cut is wet but still passable");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/crafts/mine-timber.c", "west");
    addItem("/lib/environment/items/crafts/ore-pile.c", "east");
    addExit("west", "/areas/eledhel/hadrath/red-ford-pits/0x0.c");
    addExit("east", "/areas/eledhel/hadrath/red-ford-pits/2x0.c");
    addExit("south", "/areas/eledhel/hadrath/red-ford-pits/1x1.c");
}

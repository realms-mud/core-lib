//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The tenure board stands beside the tenant lane.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/10x2.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/12x2.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/11x1.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/11x3.c");
}

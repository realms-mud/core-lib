//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "raccoon", "red fox" }));
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A broad sheep path turns toward the south folds.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/15x7.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/17x7.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/16x6.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/16x8.c");
}

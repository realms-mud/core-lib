//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The woodland lane follows the south field's stone wall.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/7x8.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/9x8.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/8x7.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/8x9.c");
    addRandomCreature(({ "badger", "raccoon" }));
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "horse", "raccoon" }));
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The east pasture bends along the paddock fence.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/15x2.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/17x2.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/16x1.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/16x3.c");
}

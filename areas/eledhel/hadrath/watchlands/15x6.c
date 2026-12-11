//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "beaver", "muskrat" }));
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A muddy channel leaves the pasture toward the south wood.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/14x6.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/16x6.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/15x5.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/15x7.c");
}

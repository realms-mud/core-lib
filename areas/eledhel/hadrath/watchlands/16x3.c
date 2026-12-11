//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setShortDescription("A track slopes south toward the sheep-fold run.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/15x3.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/17x3.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/16x2.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/16x4.c");
}

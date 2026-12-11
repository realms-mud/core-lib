//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setShortDescription("An old patrol marker stands beside a turf bank.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/0x3.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/2x3.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/1x2.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/1x4.c");
}

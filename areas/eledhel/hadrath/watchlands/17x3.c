//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    setShortDescription("The pasture's eastern lane passes a stone trough.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/16x3.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/18x3.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/17x2.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/17x4.c");
}

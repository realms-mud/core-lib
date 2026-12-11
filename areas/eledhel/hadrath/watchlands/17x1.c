//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("A shaded track follows the pasture's eastern hedge.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/16x1.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/18x1.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/17x0.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/17x2.c");
}

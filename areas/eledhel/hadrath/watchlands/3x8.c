//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A line of ash marks the start of the shepherd's cut.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/2x8.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/4x8.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/3x7.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/3x9.c");
}

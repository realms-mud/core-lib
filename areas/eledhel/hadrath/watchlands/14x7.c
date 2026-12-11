//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The old Red Ford pits open beneath the stream bank.");
    addDecorator("village road intersection");
    addExit("down", "/areas/eledhel/hadrath/red-ford-pits/0x0.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/13x7.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/15x7.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/14x6.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/14x8.c");
}

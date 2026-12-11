//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The mill brook runs past an old stone wheel-race.");
    addDecorator("village road intersection");
    addExit("down", "/areas/eledhel/hadrath/millward/0x0.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/8x6.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/10x6.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/9x5.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/9x7.c");
}

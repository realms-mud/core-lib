//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("A horse track cuts through the garrison orchard.");
    addDecorator("village road intersection");
    addObject("/areas/eledhel/hadrath/characters/rees.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/15x5.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/17x5.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/16x4.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/16x6.c");
}

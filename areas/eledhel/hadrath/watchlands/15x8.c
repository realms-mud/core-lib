//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A briar lane skirts the south remount pasture.");
    addDecorator("village road intersection");
    addObject("/areas/eledhel/hadrath/characters/annest.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/14x8.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/16x8.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/15x7.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/15x9.c");
}

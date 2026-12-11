//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A track joins the south farms to the old war-camp woods.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/9x8.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/11x8.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/10x7.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/10x9.c");
}

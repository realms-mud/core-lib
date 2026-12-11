//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "coyote", "white-tail deer" }));
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The eastern wood's edge conceals a rough war-camp path.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/17x8.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/19x8.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/18x7.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/18x9.c");
}

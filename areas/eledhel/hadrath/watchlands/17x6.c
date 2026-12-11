//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "white-tail deer", "coyote" }));
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The south lane follows a bank of red-stained gravel.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/16x6.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/18x6.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/17x5.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/17x7.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "horse", "white-tail deer" }));
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The eastern lane follows the orchard's outer hedge.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/13x4.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/15x4.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/14x3.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/14x5.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("A line of scrub marks the west ridge's lower edge.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/1x4.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/3x4.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/2x3.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/2x5.c");
    addRandomCreature(({ "gopher", "red fox" }));
}

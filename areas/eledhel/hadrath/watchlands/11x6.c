//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A streamside track leads toward the Red Ford pits.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/10x6.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/12x6.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/11x5.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/11x7.c");
    addRandomCreature(({ "otter", "mink", "muskrat" }));
}

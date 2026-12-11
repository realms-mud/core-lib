//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "red fox", "raccoon" }));
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The south village lane runs past a timber fold gate.");
    addDecorator("village road intersection");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/10x4.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/12x4.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/11x3.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/11x5.c");
}

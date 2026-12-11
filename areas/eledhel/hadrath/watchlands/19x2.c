//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "red fox", "raven" }));
    setTerrain("/lib/environment/terrain/plains.c");
    setShortDescription("The east pasture track follows the old wall.");
    addDecorator("village road T-west");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/18x2.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/19x1.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/19x3.c");
}

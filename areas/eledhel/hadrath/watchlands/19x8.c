//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "gray wolf", "white-tail deer" }));
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The south-east lane meets the woodland boundary ditch.");
    addDecorator("village road T-west");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "south");
    addExit("west", "/areas/eledhel/hadrath/watchlands/18x8.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/19x7.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/19x9.c");
}

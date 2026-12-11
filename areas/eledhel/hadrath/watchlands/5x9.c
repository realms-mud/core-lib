//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("A sheep trail opens onto a small clearing in the wood.");
    addDecorator("village road T-south");
    addObject("/areas/eledhel/hadrath/characters/ghost.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/4x9.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/6x9.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/5x8.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addRandomCreature(({ "gray wolf", "boar" }));
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The overgrown camp track passes a line of old horse pegs.");
    addDecorator("village road T-south");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/9x9.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/11x9.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/10x8.c");
}

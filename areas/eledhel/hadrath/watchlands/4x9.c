//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    setShortDescription("The old shepherd's cut turns around a stand of beech.");
    addDecorator("village road T-south");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addExit("west", "/areas/eledhel/hadrath/watchlands/3x9.c");
    addExit("east", "/areas/eledhel/hadrath/watchlands/5x9.c");
    addExit("north", "/areas/eledhel/hadrath/watchlands/4x8.c");
    addRandomCreature(({ "white-tail deer", "raccoon" }));
}

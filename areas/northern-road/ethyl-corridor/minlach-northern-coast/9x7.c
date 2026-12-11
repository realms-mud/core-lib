//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail south-west");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/trees/birch-stand.c", "north");
    addRandomCreature(({ "white-tail deer" }));
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/9x8.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/8x7.c");
}

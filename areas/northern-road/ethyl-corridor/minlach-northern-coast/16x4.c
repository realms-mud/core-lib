//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail south-west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/trees/rowan-stand.c", "north");
    addRandomCreature(({ "white-tail deer" }));
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/16x5.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/15x4.c");
}

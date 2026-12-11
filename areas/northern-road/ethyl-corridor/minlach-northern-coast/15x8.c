//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/trees/cedar-stand.c", "north");
    addRandomCreature(({ "red fox" }));
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/16x8.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/14x8.c");
}

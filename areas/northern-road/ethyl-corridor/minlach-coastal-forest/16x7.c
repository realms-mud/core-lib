//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/trees/oak-stand.c", "north");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("forest trail east-west");
    setEncounterLevel(2);
    addRandomCreature(({ "white-tail deer", "red fox" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/17x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/15x7.c");
}

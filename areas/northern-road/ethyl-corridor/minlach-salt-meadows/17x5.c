//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A rain pond attracts birds from the creek");
    addFeature("/lib/environment/features/water/pond.c", "north");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("village east-west road");
    setEncounterLevel(2);
    addRandomCreature(({ "muskrat", "raven" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/16x5.c");
}

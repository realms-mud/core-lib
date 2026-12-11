//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/tidal-pool.c", "north");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village east-west road");
    setEncounterLevel(2);
    addRandomCreature(({ "otter", "mink" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/18x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/16x5.c");
}

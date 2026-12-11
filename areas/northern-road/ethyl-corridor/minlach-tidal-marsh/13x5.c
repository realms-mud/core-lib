//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addFeature("/lib/environment/features/water/tidal-pool.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/14x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x5.c");
}

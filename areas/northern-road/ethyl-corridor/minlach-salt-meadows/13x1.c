//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A tidal pool spreads beneath the turf");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addFeature("/lib/environment/features/water/tidal-pool.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/14x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x1.c");
}

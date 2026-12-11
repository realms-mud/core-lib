//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A tide pool gathers beside the eastern ridge");
    addFeature("/lib/environment/features/water/tidal-pool.c", "north");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/16x0.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/14x0.c");
}

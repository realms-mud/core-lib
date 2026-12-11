//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Willows mark the creek's shallow crossing");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addObject("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/bethan-ord.c");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/16x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/14x5.c");
}

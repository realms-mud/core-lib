//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Cadoc's tide mark stands above the creek");
    addItem("/lib/environment/items/marine/tide-marker.c", "north");
    addFeature("/lib/environment/features/water/tidal-pool.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x5.c");
}

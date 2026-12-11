//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addItem("/lib/environment/items/marine/tide-marker.c", "east");
    addFeature("/lib/environment/features/water/tidal-pool.c", "north");
    addDecorator("coast trail north-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/10x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/10x1.c");
}

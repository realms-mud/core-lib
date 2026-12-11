//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/tidal-pool.c", "east");
    addItem("/lib/environment/items/marine/tide-marker.c", "north");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/9x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/8x3.c");
}

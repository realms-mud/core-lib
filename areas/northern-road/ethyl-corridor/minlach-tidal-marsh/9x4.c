//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/water/tidal-pool.c", "west");
    addDecorator("coast trail north-south");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/9x3.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/9x5.c");
}

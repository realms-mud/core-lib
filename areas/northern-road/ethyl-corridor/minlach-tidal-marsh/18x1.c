//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/ocean.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addDecorator("village road corner NW");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/17x1.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/18x0.c");
}

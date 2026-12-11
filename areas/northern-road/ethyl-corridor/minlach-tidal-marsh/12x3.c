//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/stream.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addDecorator("village road T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/13x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/11x3.c");
}

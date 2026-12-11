//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village road T-east");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/13x7.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x6.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x8.c");
}

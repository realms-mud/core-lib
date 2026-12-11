//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addDecorator("coast trail east-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/14x9.c");
}

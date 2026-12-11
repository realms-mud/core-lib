//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/water/pond.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x8.c");
}

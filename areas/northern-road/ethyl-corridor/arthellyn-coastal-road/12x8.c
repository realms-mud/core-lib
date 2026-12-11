//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/water/stream.c", "south");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x7.c");
}

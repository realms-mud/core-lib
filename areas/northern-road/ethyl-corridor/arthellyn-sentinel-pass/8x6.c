//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/landforms/tor.c", "south");
    addDecorator("village road corner NE");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/9x6.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/8x5.c");
}

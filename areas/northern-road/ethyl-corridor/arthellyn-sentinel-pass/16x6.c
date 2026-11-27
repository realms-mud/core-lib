//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addDecorator("village road T-south");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/16x7.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/15x6.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/17x6.c");
}

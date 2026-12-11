//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("coast trail T-south");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/water/tidal-pool.c", "north");
    addItem("/lib/environment/items/marine/tide-marker.c", "northeast");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/16x7.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/15x6.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/17x6.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("coast trail T-south");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/bluff.c", "north");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x3.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x2.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/17x2.c");
}

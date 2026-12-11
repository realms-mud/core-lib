//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("coast trail east-west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/tor.c", "south");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x1.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x1.c");
}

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
    addFeature("/lib/environment/features/trees/juniper-shrubs.c", "south");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x5.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x5.c");
}

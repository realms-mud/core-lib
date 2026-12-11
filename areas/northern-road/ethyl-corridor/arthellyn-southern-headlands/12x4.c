//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("coast trail T-north");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/landforms/hollow.c", "south");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x4.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x3.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/11x4.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("farm path south-east bend");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x3.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x4.c");
}

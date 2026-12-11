//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("coast trail east-west");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/landforms/hollow.c", "south");
    addItem("/lib/environment/items/objects/spring-votive-stones.c", "west");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/10x1.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x1.c");
}

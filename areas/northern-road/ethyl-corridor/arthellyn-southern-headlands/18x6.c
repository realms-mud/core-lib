//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("hill trail south-west bend");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/landforms/bluff.c", "north");
    addItem("/lib/environment/items/marine/boat-ramp.c", "south");
    addItem("/lib/environment/items/marine/bollard.c", "east");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/17x6.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x7.c");
}

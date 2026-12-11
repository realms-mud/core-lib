//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("hill trail south-west bend");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/hollow.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addItem("/lib/environment/items/marine/boat-ramp.c", "south");
    addItem("/lib/environment/items/marine/coiled-rope.c", "east");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x4.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x3.c");
}

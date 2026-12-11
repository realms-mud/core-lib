//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("coast trail west entry");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/hollow.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addItem("/lib/environment/items/marine/fishing-shack.c", "north");
    addItem("/lib/environment/items/marine/crate-of-fish.c", "east");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/19x1.c");
}

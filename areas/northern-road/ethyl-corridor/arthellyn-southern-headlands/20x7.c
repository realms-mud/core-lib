//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("coast trail west entry");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "south");
    addItem("/lib/environment/items/marine/crate-of-fish.c", "north");
    addItem("/lib/environment/items/marine/seafood-basket.c", "east");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/19x7.c");
}

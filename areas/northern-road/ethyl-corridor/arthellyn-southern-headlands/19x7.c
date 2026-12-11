//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("coast trail east-west");
    setTerrain("/lib/environment/terrain/pier.c");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/marine/fishing-net.c", "north");
    addItem("/lib/environment/items/marine/fish-cleaning-table.c", "east");
    addObject(
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/characters/"
        "nael-oren.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x7.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/20x7.c");
}

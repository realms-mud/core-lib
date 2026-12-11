//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addDecorator("coast trail east-west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "northwest");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x2.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x2.c");
}

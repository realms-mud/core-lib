//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/pier.c");
    addDecorator("hill trail north-east bend");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/marine/skiff.c", "west");
    addItem("/lib/environment/items/marine/mooring-post.c", "east");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x6.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/19x7.c");
}

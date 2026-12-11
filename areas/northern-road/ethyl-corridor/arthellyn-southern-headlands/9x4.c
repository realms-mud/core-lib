//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("hill trail north-east bend");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "south");
    addItem("/lib/environment/items/marine/rowboat.c", "west");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/10x4.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x3.c");
}

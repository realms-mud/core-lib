//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/bluff.c", "north");
    addItem("/lib/environment/items/objects/paired-climbing-ropes.c",
        "south");
    addDecorator("village east-west road");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/13x8.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/15x8.c");
}

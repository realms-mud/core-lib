//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addDecorator("village east-west road");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/12x3.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/14x3.c");
}

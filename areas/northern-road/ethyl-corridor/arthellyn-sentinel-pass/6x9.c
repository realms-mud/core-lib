//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/water/brook.c", "west");
    addFeature("/lib/environment/features/landforms/basin.c", "east");
    addDecorator("village garden");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/6x8.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/5x9.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/mountain.c", "north");
    addDecorator("village east-west road");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/13x7.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/11x7.c");
}

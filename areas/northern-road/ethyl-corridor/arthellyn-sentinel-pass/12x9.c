//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/landforms/mountain.c", "east");
    addFeature("/lib/environment/features/landforms/mountain.c", "west");
    addDecorator("village north-south road");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/12x0.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/12x8.c");
}

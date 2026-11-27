//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/landforms/vale.c", "east");
    addDecorator("village north-south road");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/12x0.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x8.c");
}

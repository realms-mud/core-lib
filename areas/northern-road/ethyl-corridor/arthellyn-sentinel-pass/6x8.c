//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/water/spring.c", "west");
    addFeature("/lib/environment/features/landforms/hollow.c", "south");
    addDecorator("village north-south road");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/6x7.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/6x9.c");
}

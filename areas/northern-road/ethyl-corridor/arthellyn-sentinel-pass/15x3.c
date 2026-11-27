//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addDecorator("village road corner SW");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/14x3.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/15x2.c");
}

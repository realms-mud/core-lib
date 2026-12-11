//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("hill trail north-east bend");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/landforms/bluff.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x1.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x0.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("forest trail east");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/bluff.c", "west");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x2.c");
}

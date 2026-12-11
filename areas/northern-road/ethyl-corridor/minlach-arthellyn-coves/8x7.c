//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("forest trail east");
    addFeature("/lib/environment/features/landforms/bluff.c", "west");
    addFeature("/lib/environment/features/water/rocky-sea-shore.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/9x7.c");
}

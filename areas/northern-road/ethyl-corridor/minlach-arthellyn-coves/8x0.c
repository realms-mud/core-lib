//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("farm path south dead end");
    addFeature("/lib/environment/features/landforms/hollow.c", "west");
    addFeature("/lib/environment/features/water/tidal-pool.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/8x1.c");
}

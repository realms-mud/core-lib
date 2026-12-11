//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("hill trail north-east bend");
    addFeature("/lib/environment/features/water/tidal-pool.c", "south");
    addFeature("/lib/environment/features/landforms/hollow.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addItem("/lib/environment/items/marine/seashells.c", "northwest");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/9x1.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/8x0.c");
}

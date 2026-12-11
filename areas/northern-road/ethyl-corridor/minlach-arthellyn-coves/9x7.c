//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("hill trail south-west bend");
    addFeature("/lib/environment/features/water/tidal-pool.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/landforms/hollow.c", "west");
    addItem("/lib/environment/items/marine/seashells.c", "northwest");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/9x8.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/8x7.c");
}

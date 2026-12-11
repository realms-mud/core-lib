//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("hill trail south-west bend");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/landforms/cliff.c", "south");
    addItem("/lib/environment/items/marine/coiled-rope.c", "east");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/17x6.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/18x7.c");
}

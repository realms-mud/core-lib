//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("coast trail east-west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/16x3.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/14x3.c");
}

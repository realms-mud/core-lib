//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/cliff.c", "east");
    addItem("/lib/environment/items/objects/boundary-stone.c", "south");
    addDecorator("forest trail north-west");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x9.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/cliff.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "east");
    addDecorator("forest trail T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x9.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x8.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/17x8.c");
}

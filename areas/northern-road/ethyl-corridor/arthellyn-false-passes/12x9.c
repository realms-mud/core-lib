//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "south");
    addDecorator("forest trail T-south");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x9.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/12x0.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/11x9.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addDecorator("hill pass east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x1.c");
}

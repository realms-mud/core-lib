//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/landforms/bluff.c", "north");
    addItem("/lib/environment/items/objects/hand-cart.c", "south");
    addDecorator("forest trail east-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/18x6.c");
}

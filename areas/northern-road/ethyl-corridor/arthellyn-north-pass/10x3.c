//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/objects/stone-pile.c", "north");
    addItem("/lib/environment/items/objects/packing-crate.c", "south");
    addDecorator("forest trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/11x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/9x3.c");
}

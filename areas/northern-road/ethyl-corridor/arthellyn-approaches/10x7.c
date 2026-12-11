//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addItem("/lib/environment/items/furniture/bench.c", "south");
    addItem("/lib/environment/items/objects/water-trough.c", "east");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addDecorator("village cottage");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/10x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/9x7.c");
}

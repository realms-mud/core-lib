//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addItem("/lib/environment/items/furniture/bench.c", "north");
    addDecorator("forest trail T-north");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x7.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/13x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/11x8.c");
}

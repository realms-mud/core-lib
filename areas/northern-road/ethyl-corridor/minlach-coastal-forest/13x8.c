//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/trees/oak-stand.c", "west");
    addItem("/lib/environment/items/furniture/bench.c", "north");
    addDecorator("farm path west dead end");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x8.c");
}

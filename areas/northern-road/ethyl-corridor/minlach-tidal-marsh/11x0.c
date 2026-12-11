//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addItem("/lib/environment/items/marine/tide-marker.c", "north");
    addFeature("/lib/environment/features/water/tidal-pool.c", "east");
    addDecorator("farm path south dead end");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/11x1.c");
}

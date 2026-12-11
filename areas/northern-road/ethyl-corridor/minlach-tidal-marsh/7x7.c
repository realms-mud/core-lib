//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/tidal-pool.c", "west");
    addItem("/lib/environment/items/marine/seashells.c", "south");
    addDecorator("farm path south dead end");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/7x8.c");
}

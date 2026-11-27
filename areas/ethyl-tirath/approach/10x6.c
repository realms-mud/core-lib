//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "center");
    addFeature("/lib/environment/features/water/stream.c", "north");
    addItem("/lib/environment/items/objects/packing-crate.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/ethyl-tirath/approach/11x6.c");
    addExit("west", "/areas/ethyl-tirath/approach/9x6.c");
}

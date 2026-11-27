//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c",
        "center");
    addItem("/lib/environment/items/objects/notice-board.c", "west");
    addItem("/lib/environment/items/objects/market-stall.c", "east");
    addDecorator("road");
    addExit("south", "/areas/ethyl-tirath/city/12x8.c");
    addExit("north", "/areas/ethyl-tirath/city/12x6.c");
    addExit("west", "/areas/ethyl-tirath/city/11x7.c");
}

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
    addItem("/lib/environment/items/objects/market-stall.c", "north");
    addItem("/lib/environment/items/objects/common-measure-sign.c", "west");
    addDecorator("road intersection");
    addObject("/areas/ethyl-tirath/city/characters/market-trader.c");
    addExit("south", "/areas/ethyl-tirath/city/12x6.c");
    addExit("north", "/areas/ethyl-tirath/city/12x4.c");
    addExit("west", "/areas/ethyl-tirath/city/11x5.c");
    addExit("east", "/areas/ethyl-tirath/city/13x5.c");
}

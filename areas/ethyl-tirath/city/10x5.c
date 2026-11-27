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
    addItem("/lib/environment/items/objects/market-stall.c", "east");
    addItem("/lib/environment/items/objects/hand-cart.c", "south");
    addDecorator("east-west road");
    addExit("east", "/areas/ethyl-tirath/city/11x5.c");
    addExit("west", "/areas/ethyl-tirath/city/9x5.c");
}

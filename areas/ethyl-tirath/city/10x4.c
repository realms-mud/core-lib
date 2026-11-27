//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addFeature("/lib/environment/features/floors/cobblestone-floor.c",
        "center");
    addItem("/lib/environment/items/objects/market-stall.c", "north");
    addItem("/lib/environment/items/objects/merchant-scales.c", "south");
    addDecorator("1x1 building type 2");
    addObject("/areas/ethyl-tirath/city/characters/fish-seller.c");
    addExit("east", "/areas/ethyl-tirath/city/11x4.c");
}

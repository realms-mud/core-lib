//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("The roof above Kell's ordinary freight shed");
    addDecorator("village large house");
    addItem("/lib/environment/items/objects/ladder.c", "east");
    addExit("west", "/areas/linwaeth/market-rooftops/1x0.c");
    addExit("down", "/areas/linwaeth/kell-cart-yard/2x0.c");
}

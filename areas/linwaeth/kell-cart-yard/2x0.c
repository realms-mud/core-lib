//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The ordinary freight sheds");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/objects/packing-crate.c", "north");
    addItem("/lib/environment/items/objects/hand-cart.c", "south");
    addItem("/lib/environment/items/objects/ladder.c", "east");
    addExit("west", "/areas/linwaeth/kell-cart-yard/1x0.c");
    addExit("south", "/areas/linwaeth/kell-cart-yard/2x1.c");
    addExit("up", "/areas/linwaeth/market-rooftops/2x0.c");
}

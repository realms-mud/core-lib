//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("A closed shed with a false floor");
    addDecorator("keep interior floor");
    addItem("/areas/linwaeth/items/false-floor-seam.c", "south");
    addItem("/lib/environment/items/objects/packing-crate.c", "west");
    addExit("north", "/areas/linwaeth/kell-cart-yard/2x0.c");
    addExit("west", "/areas/linwaeth/kell-cart-yard/1x1.c");
}

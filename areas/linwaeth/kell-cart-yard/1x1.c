//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/craft-workroom.c");
    setShortDescription("The yard's farriery");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/lighting/forge-fire.c", "east");
    addItem("/lib/environment/items/objects/feeding-trough.c", "south");
    addExit("north", "/areas/linwaeth/kell-cart-yard/1x0.c");
    addExit("west", "/areas/linwaeth/kell-cart-yard/0x1.c");
    addExit("east", "/areas/linwaeth/kell-cart-yard/2x1.c");
}

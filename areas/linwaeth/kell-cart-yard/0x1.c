//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The cart yard teamsters' bunkhouse");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/bed.c", "west");
    addItem("/lib/environment/items/furniture/long-table.c", "east");
    addObject("/areas/linwaeth/characters/robin-lowe.c");
    addObject("/areas/linwaeth/characters/pell-inaeus.c");
    addExit("north", "/areas/linwaeth/kell-cart-yard/0x0.c");
    addExit("east", "/areas/linwaeth/kell-cart-yard/1x1.c");
}

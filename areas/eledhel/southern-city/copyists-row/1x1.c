//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior-shop.c");
    addDecorator("floor");
    addObject("/areas/eledhel/southern-city/copyists-row/"
        "characters/rossen-vale.c");
    addItem("/lib/environment/items/furniture/workbench.c", "south");
    addItem("/lib/environment/items/furniture/book-shelf.c", "west");
    addExit("north", "/areas/eledhel/southern-city/3x8.c");
    addExit("south", "/areas/eledhel/southern-city/copyists-row/1x0.c");
    addExit("west", "/areas/eledhel/southern-city/copyists-row/0x1.c");
    addExit("east", "/areas/eledhel/southern-city/copyists-row/2x1.c");
}

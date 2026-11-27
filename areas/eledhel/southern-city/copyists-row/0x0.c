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
        "characters/jorren-pike.c");
    addItem("/lib/environment/items/furniture/scribes-desk.c", "north");
    addItem("/lib/environment/items/furniture/book-shelf.c", "east");
    addExit("south", "/areas/eledhel/southern-city/2x5.c");
    addExit("east", "/areas/eledhel/southern-city/copyists-row/1x0.c");
    addExit("north", "/areas/eledhel/southern-city/copyists-row/0x1.c");
}

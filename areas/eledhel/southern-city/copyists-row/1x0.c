//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior-shop.c");
    addDecorator("floor");
    addItem("/lib/environment/items/furniture/writing-desk.c", "north");
    addItem("/lib/environment/items/furniture/book-shelf.c", "east");
    addExit("south", "/areas/eledhel/southern-city/4x5.c");
    addExit("west", "/areas/eledhel/southern-city/copyists-row/0x0.c");
    addExit("east", "/areas/eledhel/southern-city/copyists-row/2x0.c");
    addExit("north", "/areas/eledhel/southern-city/copyists-row/1x1.c");
}

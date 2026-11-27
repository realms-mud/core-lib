//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior-shop.c");
    addDecorator("floor");
    addItem("/lib/environment/items/furniture/small-shelf.c", "west");
    addItem("/lib/environment/items/furniture/desk.c", "north");
    addExit("north", "/areas/eledhel/southern-city/2x8.c");
    addExit("south", "/areas/eledhel/southern-city/copyists-row/0x0.c");
    addExit("east", "/areas/eledhel/southern-city/copyists-row/1x1.c");
}

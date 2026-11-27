//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    addDecorator("floor");
    addItem("/lib/environment/items/furniture/writing-desk.c", "south");
    addItem("/lib/environment/items/furniture/book-shelf.c", "north");
    addExit("north", "/areas/eledhel/southern-city/4x8.c");
    addExit("south", "/areas/eledhel/southern-city/copyists-row/2x0.c");
    addExit("west", "/areas/eledhel/southern-city/copyists-row/1x1.c");
    addExit("east", "/areas/eledhel/southern-city/copyists-row/3x1.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    addDecorator("floor");
    addItem("/lib/environment/items/furniture/book-shelf.c", "north");
    addItem("/lib/environment/items/furniture/writing-desk.c", "west");
    addExit("south", "/areas/eledhel/southern-city/5x5.c");
    addExit("west", "/areas/eledhel/southern-city/copyists-row/1x0.c");
    addExit("north", "/areas/eledhel/southern-city/copyists-row/2x1.c");
}

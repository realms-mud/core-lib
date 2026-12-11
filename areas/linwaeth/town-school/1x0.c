//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    setShortDescription("The school map and reading room");
    addDecorator("keep interior west wall entry");
    addItem("/lib/environment/items/furniture/book-shelf.c", "north");
    addItem("/areas/linwaeth/items/southern-road-school-map.c", "east");
    addItem("/areas/linwaeth/items/founding-pamphlets.c", "south");
    addObject("/areas/items/books/founding-of-eledhel.c");
    addExit("west", "/areas/linwaeth/town-school/0x0.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    addItem("/lib/environment/items/furniture/book-shelf.c", "east");
    addItem("/lib/environment/items/furniture/scribes-desk.c", "west");
    addItem("/lib/environment/items/lighting/candle.c", "north");
    addDecorator("path");
    addObject("/areas/ethyl-tirath/city/characters/civic-clerk.c");
    addExit("south", "/areas/ethyl-tirath/city/magistrate/0x0.c");
}

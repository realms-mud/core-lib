//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The Sounding Line's back store");
    addItem("/lib/environment/items/furniture/small-shelf.c", "north");
    addItem("/lib/environment/items/marine/barrel.c", "east");
    addItem("/lib/environment/items/furniture/table.c", "west");

    addExit("west", "/areas/eledhel/southern-city/inn/0x1.c");
    addExit("down", "/areas/eledhel/under-city/southern-drains/19x6.c");
}

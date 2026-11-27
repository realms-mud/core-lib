//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior-shop.c");
    setShortDescription("The southern quay's ship chandlery");
    addShop(
        "/areas/eledhel/southern-city/shopInventories/chandlery.c");
    addItem("/lib/environment/items/furniture/table.c", "south");
    addItem("/lib/environment/items/marine/coiled-rope.c", "east");
    addItem("/lib/environment/items/marine/barrel-of-tar.c", "north");
    addItem("/lib/environment/items/lighting/window.c", "west");
    addObject("/areas/eledhel/southern-city/characters/merrit.c");
    addDecorator("2x1 shipwright 0x0");
    addExit("west", "/areas/eledhel/southern-city/20x8.c");
    addExitWithDoor("east", "/areas/eledhel/southern-city/22x8.c");
}

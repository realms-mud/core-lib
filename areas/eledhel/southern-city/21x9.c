//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    object shop;

    setInterior("/lib/environment/interiors/wood-interior-shop.c");
    setShortDescription("The Rook family's southern quay grocer");
    addShop("/lib/environment/shopInventories/provisions.c");
    shop = getShop();
    if (objectp(shop))
    {
        shop->name("The Rook Family Grocer");
    }
    addItem("/lib/environment/items/furniture/table.c", "south");
    addItem("/lib/environment/items/furniture/small-shelf.c", "east");
    addObject("/areas/eledhel/southern-city/characters/gessa-rook.c");
    addItem("/lib/environment/items/lighting/window.c", "west");

    addDecorator("2x1 grocer 0x0");
    addExit("west", "/areas/eledhel/southern-city/20x9.c");
    addExitWithDoor("east", "/areas/eledhel/southern-city/22x9.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The Rook grocer's pantry");
    addItem("/lib/environment/items/furniture/small-shelf.c", "north");
    addItem("/lib/environment/items/marine/barrel-of-water.c", "southwest");
    addItem("/lib/environment/items/marine/barrel.c", "south");
    addItem("/lib/environment/items/lighting/window.c", "east");

    addDecorator("2x1 building 1x0");
    addExitWithDoor("west", "/areas/eledhel/southern-city/21x9.c");
}

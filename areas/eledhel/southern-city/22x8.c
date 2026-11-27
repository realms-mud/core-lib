//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The chandlery's stores room");
    addItem("/lib/environment/items/furniture/small-shelf.c", "north");
    addItem("/lib/environment/items/marine/coiled-rope.c", "southeast");
    addItem("/lib/environment/items/marine/sail-bundle.c", "west");
    addItem("/lib/environment/items/marine/barrel-of-tar.c", "south");
    addItem("/lib/environment/items/lighting/window.c", "east");

    addDecorator("2x1 building 1x0");
    addExitWithDoor("west", "/areas/eledhel/southern-city/21x8.c");
}

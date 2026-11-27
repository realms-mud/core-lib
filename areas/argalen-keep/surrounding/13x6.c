//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");

    addItem("/lib/environment/items/lighting/window.c", "south");
    addItem("/lib/environment/items/furniture/herb-drying-rack.c", "north");
    addItem("/lib/environment/items/furniture/cabinet.c", "east");
    addItem("/lib/environment/items/lighting/oil-lamp.c", "west");

    addDecorator("village market");

    addExitWithDoor("west", "/areas/argalen-keep/surrounding/13x5.c",
        "/lib/environment/doors/plank-door.c");
}

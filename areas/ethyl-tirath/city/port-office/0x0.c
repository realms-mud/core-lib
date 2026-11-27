//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addItem("/lib/environment/items/furniture/counter.c", "east");
    addItem("/lib/environment/items/furniture/scribes-desk.c", "west");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addDecorator("path");
    addExit("north", "/areas/ethyl-tirath/city/18x5.c");
    addExit("east", "/areas/ethyl-tirath/city/port-office/0x1.c");
}

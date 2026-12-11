//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addItem("/lib/environment/items/furniture/chest.c", "east");
    addItem("/lib/environment/items/objects/rope-bundle.c", "west");
    addItem("/lib/environment/items/lighting/lantern.c", "south");
    addDecorator("path");
    addExit("west", "/areas/ethyl-tirath/city/port-office/0x0.c");
    addExit("east", "/lib/modules/domains/trading/ports/ethyl-tirath.c");
}

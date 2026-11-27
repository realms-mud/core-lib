//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    addDecorator("keep interior south T-intersection");
    addItem("/lib/environment/items/furniture/writing-desk.c", "north");
    addItem("/lib/environment/items/furniture/window-seat.c", "east");
    addItem("/lib/environment/items/lighting/candelabra.c", "west");
    addExit("east", "/areas/arthellyn/keep-interior/3x1.c");
    addExit("south", "/areas/arthellyn/keep-interior/2x2.c");
    addExit("west", "/areas/arthellyn/keep-interior/1x1.c");
}

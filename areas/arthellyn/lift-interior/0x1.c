//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior east T-intersection");
    addItem("/lib/environment/items/objects/rope-bundle.c", "center");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addExit("east", "/areas/arthellyn/lift-interior/1x1.c");
    addExit("north", "/areas/arthellyn/lift-interior/0x2.c");
    addExit("south", "/areas/arthellyn/lift-interior/0x0.c");
}

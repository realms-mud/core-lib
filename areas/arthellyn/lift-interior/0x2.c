//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior north-south hallway");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");
    addExit("north", "/areas/arthellyn/grounds/21x2.c");
    addExit("south", "/areas/arthellyn/lift-interior/0x1.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior 4-way hallway");
    addItem("/lib/environment/items/lighting/sconce.c", "east");
    addExit("east", "/areas/arthellyn/keep-interior/2x1.c");
    addExit("north", "/areas/arthellyn/keep-interior/1x0.c");
    addExit("south", "/areas/arthellyn/keep-interior/1x2.c");
    addExit("west", "/areas/arthellyn/keep-interior/0x1.c");
}

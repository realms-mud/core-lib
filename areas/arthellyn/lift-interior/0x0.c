//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior north T-intersection");
    addItem("/lib/environment/items/lighting/lantern.c", "north");
    addItem("/lib/environment/items/furniture/bench.c", "east");
    addExit("east", "/areas/arthellyn/lift-interior/1x0.c");
    addExit("north", "/areas/arthellyn/lift-interior/0x1.c");
    addExit("west", "/areas/arthellyn/grounds/22x6.c");
    addObject("/areas/arthellyn/characters/lift-engineer.c");
}

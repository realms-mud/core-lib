//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior north-west corner hallway");
    addItem("/lib/environment/items/lighting/window.c", "north");
    addObject("/areas/arthellyn/characters/lord-tirian.c");
    addExit("north", "/areas/arthellyn/keep-interior/3x0.c");
    addExit("west", "/areas/arthellyn/keep-interior/2x1.c");
}

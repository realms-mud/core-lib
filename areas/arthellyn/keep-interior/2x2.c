//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior north-east corner hallway");
    addItem("/lib/environment/items/furniture/screen.c", "east");
    addExit("east", "/areas/arthellyn/keep-interior/3x2.c");
    addExit("north", "/areas/arthellyn/keep-interior/2x1.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior west alcove");
    addItem("/lib/environment/items/furniture/armoire.c", "south");
    addExit("west", "/areas/arthellyn/keep-interior/2x2.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior south alcove");
    addItem("/lib/environment/items/lighting/lantern.c", "west");
    addExit("south", "/areas/arthellyn/keep-interior/3x1.c");
}

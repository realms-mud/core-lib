//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior south alcove");
    addItem("/lib/environment/items/lighting/lit-candle.c", "west");
    addItem("/lib/environment/items/furniture/bench.c", "east");
    addExit("south", "/areas/arthellyn/keep-interior/1x1.c");
}

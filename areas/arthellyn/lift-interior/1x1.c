//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    addDecorator("keep interior west alcove");
    addItem("/lib/environment/items/objects/rope-bundle.c", "north");
    addItem("/lib/environment/items/objects/counterweight-assembly.c",
        "center");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addExit("west", "/areas/arthellyn/lift-interior/0x1.c");
}

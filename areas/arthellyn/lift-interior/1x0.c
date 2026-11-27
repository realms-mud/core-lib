//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/workshop.c");
    addDecorator("keep interior west alcove");
    addItem("/lib/environment/items/furniture/workbench.c", "north");
    addItem("/lib/environment/items/furniture/rack.c", "north");
    addItem("/lib/environment/items/lighting/forge-fire.c", "east");
    addExit("west", "/areas/arthellyn/lift-interior/0x0.c");
    addObject("/areas/arthellyn/characters/tam-ostry.c");
}

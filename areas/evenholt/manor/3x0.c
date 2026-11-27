//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/study.c");
    addDecorator("keep interior south T-intersection");
    setShortDescription("Aglaradan's fletching room");
    addItem("/lib/environment/items/furniture/workbench.c", "north");
    addItem("/lib/environment/items/crafts/wood-shavings.c", "east");
    addExit("west", "/areas/evenholt/manor/2x0.c");
    addExit("south", "/areas/evenholt/manor/3x1.c");
    addExit("east", "/areas/evenholt/manor/4x0.c");
}

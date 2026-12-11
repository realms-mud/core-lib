//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-temple.c");
    setShortDescription("The quiet chapel of the Werric chapter");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/altar-table.c", "north");
    addItem("/lib/environment/items/lighting/candle.c", "east");
    addExit("east", "/areas/linwaeth/werric-chapter-house/1x0.c");
    addExit("south", "/areas/linwaeth/werric-chapter-house/0x1.c");
}

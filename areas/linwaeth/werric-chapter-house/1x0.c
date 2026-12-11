//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The hall of the Werric chapter");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/long-table.c", "north");
    addObject("/areas/linwaeth/characters/sir-edmar-hollin.c");
    addObject("/areas/items/books/the-werric-knighthood.c");
    addExit("west", "/areas/linwaeth/werric-chapter-house/0x0.c");
    addExit("east", "/areas/linwaeth/werric-chapter-house/2x0.c");
    addExit("south", "/areas/linwaeth/werric-chapter-house/1x1.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The steward's room in the Werric chapter");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/writing-desk.c", "north");
    addObject("/areas/linwaeth/characters/goodwife-ama-stell.c");
    addExit("north", "/areas/linwaeth/werric-chapter-house/3x0.c");
    addExit("west", "/areas/linwaeth/werric-chapter-house/2x1.c");
}

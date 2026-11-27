//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/study.c");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/writing-desk.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "west");

    addExit("west", "/areas/eledhel/southern-city/halls-of-justice/2x1.c");
    addExit("south", "/areas/eledhel/southern-city/halls-of-justice/3x0.c");
    addExit("north", "/areas/eledhel/southern-city/halls-of-justice/3x2.c");
}

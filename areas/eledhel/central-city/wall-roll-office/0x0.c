//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    setShortDescription("The public foyer of the Wall Roll office");
    addItem("/lib/environment/items/furniture/writing-desk.c", "west");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addDecorator("floor");

    addExit("west", "/areas/eledhel/central-city/8x4.c");
    addExit("north",
        "/areas/eledhel/central-city/wall-roll-office/0x1.c");
}

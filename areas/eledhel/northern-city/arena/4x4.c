//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The champions' box above the arena");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/architecture/champions-box.c", "north");
    addItem("/lib/environment/items/furniture/bench.c", "west");
    addItem("/areas/eledhel/northern-city/arena/items/champion-board.c",
        "east");
    addExit("west", "/areas/eledhel/northern-city/arena/3x4.c");
    addExit("east", "/areas/eledhel/northern-city/arena/5x4.c");
}

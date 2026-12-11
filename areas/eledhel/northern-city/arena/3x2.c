//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The arena officials' room");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");
    addItem("/lib/environment/items/furniture/writing-desk.c", "west");
    addObject("/areas/eledhel/northern-city/arena/characters/hardwin-vell.c");
    addExit("north", "/areas/eledhel/northern-city/arena/3x3.c");
    addExit("down",
        "/areas/eledhel/northern-city/arena/hypogeum/0x0.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("A small infirmary beside the lift");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/bed.c", "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");
    addExit("west",
        "/areas/eledhel/northern-city/arena/hypogeum/3x0.c");
}

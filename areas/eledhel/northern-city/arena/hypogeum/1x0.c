//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The empty pens under the arena");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/architecture/gladiator-gate.c", "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "south");
    addExit("west",
        "/areas/eledhel/northern-city/arena/hypogeum/0x0.c");
    addExit("east",
        "/areas/eledhel/northern-city/arena/hypogeum/2x0.c");
}

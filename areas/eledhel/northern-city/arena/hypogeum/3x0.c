//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The old lift room beneath the arena");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");
    addExit("west",
        "/areas/eledhel/northern-city/arena/hypogeum/2x0.c");
    addExit("east",
        "/areas/eledhel/northern-city/arena/hypogeum/4x0.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The old beast pen beneath the arena");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/architecture/gladiator-barriers.c",
        "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");
    addItem("/areas/eledhel/northern-city/arena/items/claw-marks.c",
        "west");
    addExit("west",
        "/areas/eledhel/northern-city/arena/hypogeum/1x0.c");
    addExit("east",
        "/areas/eledhel/northern-city/arena/hypogeum/3x0.c");
}

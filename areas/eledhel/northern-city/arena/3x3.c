//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The northern edge of the arena floor");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/architecture/gladiator-arena-floor.c",
        "north");
    addItem("/lib/environment/items/architecture/gladiator-barriers.c",
        "west");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "east");
    addExit("east", "/areas/eledhel/northern-city/arena/4x3.c");
    addExit("south", "/areas/eledhel/northern-city/arena/3x2.c");
}

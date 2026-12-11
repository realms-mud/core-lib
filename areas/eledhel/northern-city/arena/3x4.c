//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The west gallery above the arena floor");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/architecture/gladiator-stand.c", "west");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "north");
    addExit("down", "/areas/eledhel/northern-city/arena/4x3.c");
    addExit("east", "/areas/eledhel/northern-city/arena/4x4.c");
}

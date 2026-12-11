//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The fighters' gate below the arena");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/architecture/gladiator-gate.c", "north");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "west");
    addObject("/areas/eledhel/northern-city/arena/characters/kesta.c");
    addExit("up", "/areas/eledhel/northern-city/arena/3x2.c");
    addExit("east",
        "/areas/eledhel/northern-city/arena/hypogeum/1x0.c");
}

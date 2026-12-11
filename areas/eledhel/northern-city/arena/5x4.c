//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/northern-city/arena/arena-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The east gallery with a view of the lists");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/architecture/gladiator-stand.c", "east");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "south");
    addExit("west", "/areas/eledhel/northern-city/arena/4x4.c");
}

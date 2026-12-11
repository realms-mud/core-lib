//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("Damp stone has darkened the oldest tally racks");
    addDecorator("keep interior floor");
    addRandomCreature(({ "rat" }));
    addItem("/lib/environment/items/furniture/chest.c", "south");
    addExit("north", "/areas/eledhel/hadrath/tally-hall/0x0.c");
    addExit("east", "/areas/eledhel/hadrath/tally-hall/1x1.c");
}

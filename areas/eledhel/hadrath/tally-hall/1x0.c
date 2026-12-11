//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("Hazel tally sticks hang in numbered wall racks");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/rack.c", "north");
    addExit("west", "/areas/eledhel/hadrath/tally-hall/0x0.c");
    addExit("east", "/areas/eledhel/hadrath/tally-hall/2x0.c");
    addExit("south", "/areas/eledhel/hadrath/tally-hall/1x1.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("A bricked passage ends beneath the west tower");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/columns/ruined-pillar.c", "east");
    addExit("north", "/areas/eledhel/hadrath/tally-hall/2x0.c");
    addExit("west", "/areas/eledhel/hadrath/tally-hall/1x1.c");
}

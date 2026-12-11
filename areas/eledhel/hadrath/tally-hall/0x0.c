//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The stair from the keep stores ends in a tally vault");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/furniture/rack.c", "west");
    addExit("up", "/areas/eledhel/hadrath/grounds/2x3.c");
    addExit("east", "/areas/eledhel/hadrath/tally-hall/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/tally-hall/0x1.c");
}

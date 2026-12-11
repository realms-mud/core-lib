//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The stone-capped wellhouse beneath the stag lintel");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/objects/well.c", "north");
    addExit("up", "/areas/eledhel/hadrath/watchlands/10x2.c");
    addExit("east", "/areas/eledhel/hadrath/stag-well/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/stag-well/0x1.c");
}

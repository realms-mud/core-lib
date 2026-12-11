//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("A ledger press stands beneath a low stone arch");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/records/ledger-desk.c", "east");
    addExit("west", "/areas/eledhel/hadrath/tally-hall/1x0.c");
    addExit("south", "/areas/eledhel/hadrath/tally-hall/2x1.c");
}

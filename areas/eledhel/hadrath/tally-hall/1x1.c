//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/stone-keep.c");
    setShortDescription("The ledger room holds a book of the pasture penny");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/records/ledger-desk.c", "south");
    addExit("north", "/areas/eledhel/hadrath/tally-hall/1x0.c");
    addExit("west", "/areas/eledhel/hadrath/tally-hall/0x1.c");
    addExit("east", "/areas/eledhel/hadrath/tally-hall/2x1.c");
}

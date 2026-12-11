//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("A rough tally table stands between the pens");
    addDecorator("ruined interior floor");
    addObject("/areas/eledhel/hadrath/characters/madoc.c");
    addItem("/lib/environment/items/records/ledger-desk.c", "east");
    addExit("north", "/areas/eledhel/hadrath/old-muster-ground/1x0.c");
    addExit("west", "/areas/eledhel/hadrath/old-muster-ground/0x1.c");
    addExit("south", "/areas/eledhel/hadrath/old-muster-ground/1x2.c");
}

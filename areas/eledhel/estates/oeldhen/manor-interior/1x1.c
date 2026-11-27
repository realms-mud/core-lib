//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/wood-interior.c");
    setShortDescription("The Oeldhen estate office");
    addDecorator("keep interior floor");
    addItem("/lib/environment/items/lighting/lit-sconce.c", "north");
    addItem("/lib/environment/items/records/ledger-desk.c", "east");
    addObject("/areas/eledhel/estates/oeldhen/characters/reeve.c");
    addExit("east", "/areas/eledhel/estates/oeldhen/manor-interior/2x1.c");
    addExit("north", "/areas/eledhel/estates/oeldhen/manor-interior/1x2.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
virtual inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/study.c");
    setShortDescription("The registrar's chamber, quiet behind the archive");
    addItem("/lib/environment/items/records/ledger-desk.c", "west");
    addItem("/lib/environment/items/furniture/book-shelf.c", "north");
    addObject("/areas/eledhel/central-city/characters/registrar-haldis.c");
    addDecorator("floor");

    addExit("south",
        "/areas/eledhel/central-city/wall-roll-office/1x1.c");
}

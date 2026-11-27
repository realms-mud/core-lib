//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    setShortDescription("An archive of petitions and pending house claims");
    addItem("/lib/environment/items/records/ledger-desk.c", "east");
    addItem("/lib/environment/items/furniture/book-shelf.c", "north");
    addDecorator("floor");

    addInvestigationClue("claim notice",
        "/areas/eledhel/central-city/quests/struck-from-the-roll.c",
        "checkClaimNotice", "A neighboring owner filed for Tessaly's "
        "house on the same day the incorrect removal was copied into "
        "the public register.");

    addExit("west",
        "/areas/eledhel/central-city/wall-roll-office/0x1.c");
    addExit("north",
        "/areas/eledhel/central-city/wall-roll-office/1x2.c");
}

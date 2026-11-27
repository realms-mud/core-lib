//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/library.c");
    setShortDescription("Copyists compare the bound Roll with its duplicates");
    addItem("/lib/environment/items/furniture/writing-desk.c", "west");
    addItem("/lib/environment/items/furniture/book-shelf.c", "north");
    addObject("/areas/eledhel/central-city/characters/records-copyist.c");
    addDecorator("floor");

    addInvestigationClue("roll page",
        "/areas/eledhel/central-city/quests/struck-from-the-roll.c",
        "readRollPage", "The Wall Roll shows Widow Tessaly removed "
        "after her husband's death, though the date beside the entry "
        "does not match the registrar's copy.");
    addInvestigationClue("copying slip",
        "/areas/eledhel/central-city/quests/struck-from-the-roll.c",
        "findCopyingSlip", "A misfiled copying slip bears the same "
        "date as the disputed entry and Arlo's initials.");

    addExit("south",
        "/areas/eledhel/central-city/wall-roll-office/0x0.c");
    addExit("east",
        "/areas/eledhel/central-city/wall-roll-office/1x1.c");
}

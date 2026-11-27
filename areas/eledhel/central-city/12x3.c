//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    setShortDescription("A narrow residential street north of the theater");
    addItem("/areas/eledhel/central-city/items/dead-letter-box.c", "west");
    addObject("/areas/eledhel/central-city/characters/letter-carrier.c");
    addDecorator("north-south road");

    addInvestigationClue("marriage letter",
        "/areas/eledhel/central-city/quests/struck-from-the-roll.c",
        "recoverMarriageLetter", "Caranor finds Tessaly's marriage "
        "letter in the dead-letter box. The address is old, but the "
        "signature and date match the original Wall Roll entry.");

    addExit("north", "/areas/eledhel/central-city/12x4.c");
    addExit("south", "/areas/eledhel/central-city/12x2.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/central-rural/quests/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    addDecorator("ruined interior east entry alcove");
    addItem("/lib/environment/items/objects/packing-crate.c", "north");
    addItem("/areas/eledhel/central-rural/items/farm-tally-board.c",
        "south");
    addInvestigationClue("tally board",
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
        "readTallyBoard",
        "A three-pronged crowfoot is burned beside rows of night-load "
        "notches. Several fresh marks are grouped by moon phase.");

    addExit("east", "/areas/eledhel/central-rural/cellar/2x1.c");
}

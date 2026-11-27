//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/areas/eledhel/central-rural/quests/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    addDecorator("ruined interior south-west corner hallway");
    addFeature("/lib/environment/features/caves/timber-supports.c",
        "north");
    addItem("/lib/environment/items/objects/packing-crate.c", "east");
    addInvestigationClue("false wall cache",
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
        "findIronCache",
        "New planks hide six unstamped iron bars, each marked with a "
        "crowfoot. Dust is broken by fresh cart grit.");

    addExit("west", "/areas/eledhel/central-rural/cellar/2x1.c");
    addExit("south", "/areas/eledhel/central-rural/cellar/3x2.c");
}

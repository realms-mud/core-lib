//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/areas/eledhel/central-rural/quests/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The common threshing yard");
    addDecorator("farm threshing yard");
    addItem("/lib/environment/items/objects/sack-pile.c", "south");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addBuildingWithDoor("/lib/environment/buildings/trades/granary.c",
        "west", "/areas/eledhel/central-rural/20x4.c",
        "/lib/environment/doors/plank-door.c");
    addObject("/areas/eledhel/central-rural/characters/bennic/bennic.c");
    addInvestigationClue("broken ploughshare",
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
        "inspectBrokenShare",
        "The share split through a dark, brittle bar. It carries no "
        "crown assay stamp; a three-pronged crowfoot has been cut into "
        "the tang.");
    addExit("east", "/areas/eledhel/central-rural/22x4.c");
    addExit("south", "/areas/eledhel/central-rural/21x3.c");
    addExit("north", "/areas/eledhel/central-rural/21x5.c");
}

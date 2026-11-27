//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/areas/eledhel/central-rural/quests/investigation-room.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setShortDescription("The stream mill's loading yard");
    addDecorator("farm track T-west");
    addFeature("/lib/environment/features/water/river-with-bridge.c", "west");
    addItem("/lib/environment/items/crafts/flour-sack.c", "east");
    addInvestigationClue("cracked mill pin",
        "/areas/eledhel/central-rural/quests/iron-that-coughs.c",
        "compareMillPin",
        "The mill's iron gudgeon pin has cracked along a dull, uneven "
        "grain. A small crowfoot cut marks the end beneath the grease.");
    addInvestigationClue("rim band",
        "/areas/eledhel/central-rural/quests/a-thumb-short.c",
        "traceRimBand",
        "A new iron rim band on Torven's measure is swollen at one "
        "joint and carries a tiny crowfoot cut.");
    addBuildingWithDoor("/lib/environment/buildings/trades/water-mill.c",
        "south", "/areas/eledhel/central-rural/23x2.c",
        "/lib/environment/doors/plank-door.c");
    addExit("north", "/areas/eledhel/central-rural/23x4.c");
    addExit("west", "/areas/eledhel/central-rural/22x3.c");
}

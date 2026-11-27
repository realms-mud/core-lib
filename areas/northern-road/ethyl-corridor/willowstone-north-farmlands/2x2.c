//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

private string Quest =
    "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/"
    "quests/fold-bell.c";

/////////////////////////////////////////////////////////////////////////////
protected void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    setEncounterLevel(3);
    addNonCombatCreature(({ "red fox" }));
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addDecorator("village garden");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/2x3.c");
    addInvestigationClue("bell under the trough", Quest, "findBell",
        "A small flock bell lies under the stone trough, its leather "
        "strap caught between two blocks. The fox tracks stop short of "
        "the fold; nothing has disturbed the flock.");
}

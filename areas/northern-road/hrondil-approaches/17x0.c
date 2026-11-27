//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

private string Quest =
    "/areas/northern-road/hrondil-approaches/quests/tor-beacon.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");

    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/landforms/tor.c", "north");
    addFeature("/lib/environment/features/ruins/relay-tower.c", "northeast");
    addItem("/lib/environment/items/objects/signPost.c", "southeast");
    addObject("/areas/northern-road/hrondil-approaches/characters/"
        "beacon-warden-sefa.c");
    setEncounterLevel(5);
    addNonCombatCreature(({ "raven" }));

    addDecorator("village east-west road");

    addExit("east", "/areas/northern-road/hrondil-approaches/18x0.c");
    addExit("west", "/areas/northern-road/hrondil-approaches/16x0.c");
    addInvestigationClue("old mirror bracket", Quest, "inspectBeacon",
        "The old iron bracket points northeast but its mirror socket is "
        "empty. The platform stones are sound. A rain cistern has been "
        "swept clean, though it holds no water.");
}

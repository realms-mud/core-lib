//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("The dry chamber, floored with planks");
    addDecorator("ruined interior east-west hallway");
    addFeature("/lib/environment/features/floors/wood-plank-floor.c",
        "north");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addItem("/lib/environment/items/furniture/bed.c", "south");
    setEncounterLevel(1);
    addNonCombatCreature(({ "rat" }));
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "rat-feed-cache.c", "north");
    addInvestigationClue("bread cache",
        "/areas/eledhel/under-city/southern-drains/quests/rat-season.c",
        "inspectBreadCache",
        "Bread heels are tucked into a dry niche. Fresh crumbs and "
        "repeated bites confirm that someone deliberately feeds the "
        "rats, but nothing here identifies who.");

    addExit("west", "/areas/eledhel/under-city/southern-drains/17x7.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/19x7.c");
}

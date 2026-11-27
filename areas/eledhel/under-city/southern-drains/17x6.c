//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("A dry passage under the old inn store");
    addDecorator("ruined interior north-west corner hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "west");
    setEncounterLevel(3);
    addNonCombatCreature(({ "rat", "raccoon" }));

    addExit("west", "/areas/eledhel/under-city/southern-drains/16x6.c");
    addExit("north", "/areas/eledhel/under-city/southern-drains/17x5.c");
}

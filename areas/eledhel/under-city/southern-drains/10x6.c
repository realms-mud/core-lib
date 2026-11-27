//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    setShortDescription("A settling pool below the dye-house drains");
    addDecorator("ruined interior east T-intersection");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "south");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "dye-sump.c", "east");
    setEncounterLevel(1);
    addNonCombatCreature(({ "rat", "muskrat" }));

    addExit("north", "/areas/eledhel/under-city/southern-drains/10x5.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/11x6.c");
    addExit("south", "/areas/eledhel/under-city/southern-drains/10x7.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior north-south hallway east entry");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "dye-sump.c", "west");
    addInvestigationClue("dye sump",
        "/areas/eledhel/under-city/southern-drains/quests/"
        "rain-in-physic-garden.c",
        "inspectDyeSump",
        "A fresh plank diverts garden runoff into the main channel. "
        "The board can be removed, but the joint could take a fitted "
        "sluice instead.");

    addExit("south", "/areas/eledhel/under-city/southern-drains/12x6.c");
    addExit("north", "/areas/eledhel/under-city/southern-drains/12x8.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/13x7.c");
}

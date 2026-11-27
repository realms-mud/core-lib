//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior north-south hallway east-west entry");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "drain-tally-wall.c", "west");
    addInvestigationClue("tally wall",
        "/areas/eledhel/under-city/southern-drains/quests/"
        "rain-in-physic-garden.c",
        "inspectTallyWall",
        "The chalk levels fall sharply during the week the lower "
        "garden drains were diverted. The dates are older than the "
        "latest complaints.");
    addObject("/areas/eledhel/under-city/southern-drains/characters/"
        "mother-ottilie.c");

    addExit("south", "/areas/eledhel/under-city/southern-drains/12x5.c");
    addExit("north", "/areas/eledhel/under-city/southern-drains/12x7.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/13x6.c");
    addExit("west", "/areas/eledhel/under-city/southern-cistern/0x0.c");
}

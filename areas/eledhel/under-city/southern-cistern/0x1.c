//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

private string QuestPath =
    "/areas/eledhel/southern-city/church-of-ilyrth/quests/"
    "cistern-morning-measure.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior north-south hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "south");
    addItem("/areas/eledhel/southern-city/church-of-ilyrth/items/"
        "cistern-gauge.c", "east");
    addInvestigationClue("cistern gauge", QuestPath,
        "inspectCisternGauge",
        "The brass gauge reads below the last draw-slate mark. The "
        "church's slate shows no water taken since the cistern was "
        "closed for the night. The measure is unusual, but gives no "
        "cause.");

    addExit("south", "/areas/eledhel/under-city/southern-cistern/0x2.c");
    addExit("north", "/areas/eledhel/under-city/southern-cistern/0x0.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin-hallway.c");
    addDecorator("ruined interior east-west hallway");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "east");
    addItem("/areas/eledhel/under-city/southern-drains/items/"
        "rat-tracks.c", "north");
    addInvestigationClue("rat tracks",
        "/areas/eledhel/under-city/southern-drains/quests/rat-season.c",
        "inspectRatTracks",
        "The repeated tracks leave the runoff and converge on the old "
        "dry chamber. The rats are using a steady food source there.");

    addExit("west", "/areas/eledhel/under-city/southern-drains/16x7.c");
    addExit("east", "/areas/eledhel/under-city/southern-drains/18x7.c");
}

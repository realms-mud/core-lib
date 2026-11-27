//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

private string QuestPath =
    "/areas/eledhel/southern-city/quests/pier-three-lamp.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/pier.c");
    addFeature("/lib/environment/features/water/ocean.c", "east");
    addFeature("/lib/environment/features/water/ocean.c", "south");
    addFeature("/lib/environment/features/water/ocean.c", "north");

    addDecorator("dock end");
    addItem("/areas/eledhel/southern-city/items/"
        "pier-three-lamp.c", "south");
    addInvestigationClue("pier three lamp", QuestPath,
        "identifyTarenLamp",
        "After the midnight watch change, a weathered sailor trims and "
        "relights the lamp. It is Taren, the retired sailor from Lantern "
        "Row. He turns the light toward the sea and leaves it burning.");
    addExit("west", "/areas/eledhel/southern-city/23x4.c");
}

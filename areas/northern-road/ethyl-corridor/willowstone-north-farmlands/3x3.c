//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/investigationRoom.c";

private string Quest =
    "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/"
    "quests/fold-bell.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addDecorator("village east-west road");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/4x3.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/2x3.c");
    addInvestigationClue("bent gate", Quest, "inspectGate",
        "The gate is bent at the hinge, but its fastening has not been "
        "cut. A few dark strands of wool cling to the rough rail.");
}

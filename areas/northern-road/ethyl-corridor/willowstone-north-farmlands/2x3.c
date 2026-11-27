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
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addDecorator("village road corner NE");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/3x3.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/2x2.c");
    addInvestigationClue("wool snag", Quest, "followWool",
        "Wool caught on the wall leads to the old trough. The flock "
        "has passed here recently, but the bell is not in the grass.");
}

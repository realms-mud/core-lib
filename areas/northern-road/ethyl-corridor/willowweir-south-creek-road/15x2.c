//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/vegetation/ash-coppice.c",
        "south");
    addDecorator("village east-west road");
    addNonCombatCreature(({ "red fox" }));
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/16x2.c");
}

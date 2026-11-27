//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("The lowest store floods at a high spring tide");
    setEncounterLevel(2);
    addRandomCreature(({ "rat", "otter" }));
    addDecorator("ruined interior north-west corner hallway");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/2x0.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/1x1.c");
}

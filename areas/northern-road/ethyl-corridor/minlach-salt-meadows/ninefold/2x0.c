//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ruin-exterior.c");
    setShortDescription("A broken wall protects the north pan");
    addItem("/lib/environment/items/objects/stone-pile.c", "north");
    addDecorator("farm track T-south");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/1x0.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/2x1.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/3x0.c");
}

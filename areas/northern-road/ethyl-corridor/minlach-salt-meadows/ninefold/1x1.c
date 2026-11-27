//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ruin-exterior.c");
    setShortDescription("A shell shrine stands in the old pan yard");
    addItem("/lib/environment/items/marine/seashells.c", "south");
    addDecorator("farm track east-west");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/0x1.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/2x1.c");
}

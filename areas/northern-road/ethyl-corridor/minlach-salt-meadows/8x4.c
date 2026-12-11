//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The Salt House yard above the creek mouth");
    addItem("/lib/environment/items/marine/fishing-net.c", "east");
    addItem("/lib/environment/items/objects/hunter-shelter.c", "west");
    addObject("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/wenna-hask.c");
    addObject("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/tamsin-orrow.c");
    addDecorator("village north-south road");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x3.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x5.c");
}

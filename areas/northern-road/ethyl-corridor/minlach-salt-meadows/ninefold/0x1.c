//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ruin-exterior.c");
    setShortDescription("The flood line marks the west pan's inner wall");
    addItem("/lib/environment/items/objects/wooden-fence.c", "west");
    addDecorator("farm path north-east bend");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/0x0.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/1x1.c");
}

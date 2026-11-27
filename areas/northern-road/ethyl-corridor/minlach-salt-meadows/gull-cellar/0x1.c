//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("The old salt vault's narrow receiving passage");
    addItem("/lib/environment/items/objects/packing-crate.c", "north");
    addDecorator("ruined interior south-east corner hallway");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/0x0.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/1x1.c");
}

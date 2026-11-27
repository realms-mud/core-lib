//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("The low entrance beneath the sea dike");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c");
    addDecorator("ruined interior north-west corner hallway");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x4.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/0x1.c");
}

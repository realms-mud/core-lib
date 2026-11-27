//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/cave.c");
    setShortDescription("Forged cargo seals lie beside the salt sacks");
    addItem("/lib/environment/items/records/cargo-slate.c", "east");
    addDecorator("ruined interior south-west corner hallway");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/1x1.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/2x0.c");
}

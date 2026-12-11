//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/inn.c");
    addDecorator("coast trail east-west");
    addItem("/lib/environment/items/furniture/long-table.c", "none");
    addItem("/lib/environment/items/furniture/bench.c", "west");
    addItem("/lib/environment/items/lighting/hearth.c", "north");
    addObject(
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/characters/"
        "sella-morn.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x1.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/20x1.c");
}

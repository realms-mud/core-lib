//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setInterior("/lib/environment/interiors/ruin.c");
    setShortDescription("The old ford-gauge threshold");
    addItem("/lib/environment/items/lighting/oil-lamp.c", "east");
    addDecorator("ruined interior floor");
    addObject(
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/"
        "characters/tarin-venn.c");
    addExit("up",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/ford-stones.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x1.c");
}

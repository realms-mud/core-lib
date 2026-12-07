//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("minlach-salt-meadows", "temperate", 1495, 240, 10, 1);
    setRegionName("The Ninefold");
    setRegionType("rural");
    setRegionLevel(3);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(4, 2);

    setEntryCoordinate(0, 0,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/0x0.c", "south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x0.c");
    setCoordinate(1, 0,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/1x0.c", "road");
    setCoordinate(2, 0,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/2x0.c", "road");
    setCoordinate(3, 0,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/3x0.c", "road");
    setCoordinate(0, 1,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/0x1.c", "room");
    setCoordinate(1, 1,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/1x1.c", "road");
    setCoordinate(2, 1,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/2x1.c", "road");
    setCoordinate(3, 1,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/3x1.c", "room");
}

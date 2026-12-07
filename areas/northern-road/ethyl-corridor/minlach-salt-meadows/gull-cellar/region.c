//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("minlach-salt-meadows", "temperate", 1495, 240, 10, 1);
    setRegionName("The Gull Cellar");
    setRegionType("cave");
    setRegionLevel(3);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(3, 2);

    setEntryCoordinate(0, 0,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/0x0.c", "west",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x4.c");
    setCoordinate(0, 1,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/0x1.c", "room");
    setCoordinate(1, 0,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/1x0.c", "room");
    setCoordinate(1, 1,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/1x1.c", "room");
    setCoordinate(2, 0,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/2x0.c", "room");
    setCoordinate(2, 1,
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "gull-cellar/2x1.c", "room");
}

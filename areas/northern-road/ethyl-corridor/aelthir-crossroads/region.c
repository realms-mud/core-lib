//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("aelthir-crossroads", "temperate", 1490, 215, 100, 0);
    setRegionName("Aelthir Crossroads");
    setRegionType("rural");
    setRegionLevel(5);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x9.c", "south",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/12x0.c");

    setCoordinate(12, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x8.c", "road");
    setCoordinate(11, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/11x8.c", "road");
    setCoordinate(10, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/10x8.c", "road");
    setCoordinate(9, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x8.c", "road");
    setCoordinate(8, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x8.c", "road");
    setCoordinate(8, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x7.c", "road");
    setCoordinate(9, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x7.c", "road");
    setCoordinate(10, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/10x7.c", "road");
    setCoordinate(11, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/11x7.c", "road");
    setCoordinate(12, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x7.c", "road");
    setCoordinate(13, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/13x7.c", "road");
    setCoordinate(14, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/14x7.c", "road");
    setCoordinate(15, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x7.c", "road");
    setCoordinate(16, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/16x7.c", "road");
    setCoordinate(16, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/16x6.c", "road");
    setCoordinate(15, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x6.c", "road");
    setCoordinate(14, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/14x6.c", "road");
    setCoordinate(13, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/13x6.c", "road");
    setCoordinate(12, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x6.c", "road");
    setCoordinate(11, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/11x6.c", "road");
    setCoordinate(10, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/10x6.c", "road");
    setCoordinate(9, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x6.c", "road");
    setCoordinate(8, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x6.c", "road");
    setCoordinate(8, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x5.c", "road");
    setCoordinate(9, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x5.c", "road");
    setCoordinate(10, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/10x5.c", "road");
    setCoordinate(11, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/11x5.c", "road");
    setCoordinate(12, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x5.c", "road");
    setCoordinate(13, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/13x5.c", "road");
    setCoordinate(14, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/14x5.c", "road");
    setCoordinate(15, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x5.c", "road");
    setCoordinate(16, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/16x5.c", "road");
    setCoordinate(16, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/16x4.c", "road");
    setCoordinate(15, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x4.c", "road");
    setCoordinate(14, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/14x4.c", "road");
    setCoordinate(13, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/13x4.c", "road");
    setCoordinate(12, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x4.c", "road");
    setCoordinate(11, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/11x4.c", "road");
    setCoordinate(10, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/10x4.c", "road");
    setCoordinate(9, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x4.c", "road");
    setCoordinate(8, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x4.c", "road");
    setCoordinate(8, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x3.c", "road");
    setCoordinate(9, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x3.c", "road");
    setCoordinate(10, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/10x3.c", "road");
    setCoordinate(11, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/11x3.c", "road");
    setCoordinate(12, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x3.c", "road");
    setCoordinate(12, 2,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x2.c", "road");
    setCoordinate(12, 1,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x1.c", "road");
    setExitCoordinate(12, 0,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/12x0.c",
        "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/12x9.c");

    setCoordinate(13, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/13x8.c", "room");
    setCoordinate(14, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/14x8.c", "room");
    setCoordinate(15, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x8.c", "room");
    setCoordinate(15, 9,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x9.c", "room");
    setCoordinate(16, 9,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/16x9.c", "room");
    setCoordinate(7, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/7x7.c", "room");
    setCoordinate(6, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/6x7.c", "room");
    setCoordinate(6, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/6x8.c", "room");
    setCoordinate(6, 9,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/6x9.c", "room");
    setCoordinate(5, 9,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/5x9.c", "room");
    setCoordinate(7, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/7x5.c", "room");
    setCoordinate(6, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/6x5.c", "room");
    setCoordinate(5, 5,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/5x5.c", "room");
    setCoordinate(5, 4,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/5x4.c", "room");
    setCoordinate(5, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/5x3.c", "room");
    setCoordinate(17, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/17x6.c", "room");
    setCoordinate(18, 6,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/18x6.c", "room");
    setCoordinate(18, 7,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/18x7.c", "room");
    setCoordinate(18, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/18x8.c", "room");
    setCoordinate(19, 8,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/19x8.c", "room");
    setCoordinate(13, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/13x3.c", "room");
    setCoordinate(14, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/14x3.c", "room");
    setCoordinate(15, 3,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x3.c", "room");
    setCoordinate(15, 2,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x2.c", "room");
    setCoordinate(16, 2,
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/16x2.c", "room");
}

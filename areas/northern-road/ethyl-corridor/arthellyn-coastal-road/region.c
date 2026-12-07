//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("arthellyn-coastal-road", "temperate",
        1495, 190, 50, 1);
    setRegionName("Arthellyn Coastal Road");
    setRegionType("rural");
    setRegionLevel(6);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x9.c",
        "south",
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x0.c");
    setExitCoordinate(12, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x0.c", "north");

    setCoordinate(13, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x9.c", "road");
    setCoordinate(14, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x9.c", "road");
    setCoordinate(15, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x9.c", "road");
    setCoordinate(16, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x9.c", "road");
    setCoordinate(17, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x9.c", "road");
    setCoordinate(18, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x9.c", "road");
    setCoordinate(19, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x9.c", "road");
    setCoordinate(20, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x9.c", "road");
    setCoordinate(20, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x8.c", "road");
    setCoordinate(19, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x8.c", "road");
    setCoordinate(18, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x8.c", "road");
    setCoordinate(17, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x8.c", "road");
    setCoordinate(16, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x8.c", "road");
    setCoordinate(15, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x8.c", "road");
    setCoordinate(14, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x8.c", "road");
    setCoordinate(13, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x8.c", "road");
    setCoordinate(12, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x8.c", "road");
    setCoordinate(12, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x7.c", "road");
    setCoordinate(13, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x7.c", "road");
    setCoordinate(14, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x7.c", "road");
    setCoordinate(15, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x7.c", "road");
    setCoordinate(16, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x7.c", "road");
    setCoordinate(17, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x7.c", "road");
    setCoordinate(18, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x7.c", "road");
    setCoordinate(19, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x7.c", "road");
    setCoordinate(20, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x7.c", "road");
    setCoordinate(20, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x6.c", "road");
    setCoordinate(19, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x6.c", "road");
    setCoordinate(18, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x6.c", "road");
    setCoordinate(17, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x6.c", "road");
    setCoordinate(16, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x6.c", "road");
    setCoordinate(15, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x6.c", "road");
    setCoordinate(14, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x6.c", "road");
    setCoordinate(13, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x6.c", "road");
    setCoordinate(12, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x6.c", "road");
    setCoordinate(12, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x5.c", "road");
    setCoordinate(13, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x5.c", "road");
    setCoordinate(14, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x5.c", "road");
    setCoordinate(15, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x5.c", "road");
    setCoordinate(16, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x5.c", "road");
    setCoordinate(16, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x4.c", "road");
    setCoordinate(15, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/15x4.c", "road");
    setCoordinate(14, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/14x4.c", "road");
    setCoordinate(13, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x4.c", "road");
    setCoordinate(12, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x4.c", "road");
    setCoordinate(12, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x3.c", "road");
    setCoordinate(12, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x2.c", "road");
    setCoordinate(12, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x1.c", "road");

    setCoordinate(11, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/11x9.c", "path");
    setCoordinate(10, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x9.c", "path");
    setCoordinate(9, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x9.c", "path");
    setCoordinate(8, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/8x9.c", "path");
    setCoordinate(8, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/8x8.c", "path");
    setCoordinate(9, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x8.c", "path");
    setCoordinate(10, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x8.c", "path");
    setCoordinate(10, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x7.c", "path");
    setCoordinate(9, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x7.c", "room");
    setCoordinate(17, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x5.c", "path");
    setCoordinate(18, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x5.c", "path");
    setCoordinate(19, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x5.c", "path");
    setCoordinate(20, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x5.c", "path");
    setCoordinate(20, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x4.c", "path");
    setCoordinate(19, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x4.c", "path");
    setCoordinate(18, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x4.c", "path");
    setCoordinate(18, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x3.c", "room");
    setCoordinate(11, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/11x2.c", "path");
    setCoordinate(10, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x2.c", "path");
    setCoordinate(9, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x2.c", "path");
    setCoordinate(8, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/8x2.c", "path");
    setCoordinate(8, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/8x1.c", "path");
    setCoordinate(9, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/9x1.c", "path");
    setCoordinate(10, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x1.c", "path");
    setCoordinate(10, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/10x0.c", "room");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("arthellyn-southern-headlands", "temperate",
        1505, 225, 120, 1);
    setRegionName("Arthellyn Southern Headlands");
    setRegionType("rural");
    setRegionLevel(6);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x9.c", "south",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/12x0.c");
    setExitCoordinate(12, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x0.c", "north");

    setCoordinate(13, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x9.c", "road");
    setCoordinate(14, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x9.c", "road");
    setCoordinate(15, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x9.c", "road");
    setCoordinate(16, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x9.c", "road");
    setCoordinate(12, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x8.c", "road");
    setCoordinate(13, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x8.c", "road");
    setCoordinate(14, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x8.c", "road");
    setCoordinate(15, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x8.c", "road");
    setCoordinate(16, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x8.c", "road");
    setCoordinate(12, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x7.c", "road");
    setCoordinate(13, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x7.c", "road");
    setCoordinate(14, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x7.c", "road");
    setCoordinate(15, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x7.c", "road");
    setCoordinate(16, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x7.c", "road");
    setCoordinate(12, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x6.c", "road");
    setCoordinate(13, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x6.c", "road");
    setCoordinate(14, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x6.c", "road");
    setCoordinate(15, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x6.c", "road");
    setCoordinate(16, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x6.c", "road");
    setCoordinate(12, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x5.c", "road");
    setCoordinate(13, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x5.c", "road");
    setCoordinate(14, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x5.c", "road");
    setCoordinate(15, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x5.c", "road");
    setCoordinate(16, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x5.c", "road");
    setCoordinate(12, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x4.c", "road");
    setCoordinate(13, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x4.c", "road");
    setCoordinate(14, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x4.c", "road");
    setCoordinate(15, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x4.c", "road");
    setCoordinate(16, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x4.c", "road");
    setCoordinate(12, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x3.c", "road");
    setCoordinate(13, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x3.c", "road");
    setCoordinate(14, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x3.c", "road");
    setCoordinate(15, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x3.c", "road");
    setCoordinate(16, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x3.c", "road");
    setCoordinate(12, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x2.c", "road");
    setCoordinate(11, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/11x2.c", "path");
    setCoordinate(13, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x2.c", "road");
    setCoordinate(14, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x2.c", "road");
    setCoordinate(15, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x2.c", "road");
    setCoordinate(16, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x2.c", "road");
    setCoordinate(12, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/12x1.c", "road");
    setCoordinate(13, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x1.c", "road");
    setCoordinate(14, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x1.c", "road");
    setCoordinate(15, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x1.c", "road");
    setCoordinate(16, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x1.c", "road");
    setCoordinate(13, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/13x0.c", "road");
    setCoordinate(14, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/14x0.c", "road");
    setCoordinate(15, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/15x0.c", "road");
    setCoordinate(16, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/16x0.c", "road");

    setCoordinate(11, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/11x8.c", "path");
    setCoordinate(10, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/10x8.c", "path");
    setCoordinate(9, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x8.c", "path");
    setCoordinate(9, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x7.c", "path");
    setCoordinate(8, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x7.c", "path");

    setCoordinate(17, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/17x6.c", "path");
    setCoordinate(18, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x6.c", "path");
    setCoordinate(18, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x7.c", "path");
    setCoordinate(19, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/19x7.c", "path");
    setCoordinate(20, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/20x7.c", "path");

    setCoordinate(11, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/11x4.c", "path");
    setCoordinate(10, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/10x4.c", "path");
    setCoordinate(9, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x4.c", "path");
    setCoordinate(9, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x3.c", "path");
    setCoordinate(8, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x3.c", "path");

    setCoordinate(17, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/17x2.c", "path");
    setCoordinate(18, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x2.c", "path");
    setCoordinate(18, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/18x1.c", "path");
    setCoordinate(19, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/19x1.c", "path");
    setCoordinate(20, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/20x1.c", "path");

    setCoordinate(11, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/11x1.c", "path");
    setCoordinate(10, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/10x1.c", "path");
    setCoordinate(9, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/9x1.c", "path");
    setCoordinate(8, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x1.c", "path");
    setCoordinate(8, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-southern-headlands/8x0.c", "path");
}

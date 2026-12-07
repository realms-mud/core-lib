//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("arthellyn-false-passes", "temperate",
        1455, 175, 500, 0);
    setRegionName("Arthellyn False Passes");
    setRegionType("rural");
    setRegionLevel(9);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x9.c", "south",
        "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/12x0.c");

    setCoordinate(12, 9, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x9.c", "road");
    setCoordinate(13, 9, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x9.c", "road");
    setCoordinate(14, 9, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x9.c", "road");
    setCoordinate(15, 9, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x9.c", "road");
    setCoordinate(16, 9, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x9.c", "road");

    setCoordinate(12, 8, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x8.c", "road");
    setCoordinate(13, 8, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x8.c", "road");
    setCoordinate(14, 8, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x8.c", "road");
    setCoordinate(15, 8, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x8.c", "road");
    setCoordinate(16, 8, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x8.c", "road");

    setCoordinate(12, 7, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x7.c", "road");
    setCoordinate(13, 7, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x7.c", "road");
    setCoordinate(14, 7, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x7.c", "road");
    setCoordinate(15, 7, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x7.c", "road");
    setCoordinate(16, 7, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x7.c", "road");

    setCoordinate(12, 6, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x6.c", "road");
    setCoordinate(13, 6, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x6.c", "road");
    setCoordinate(14, 6, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x6.c", "road");
    setCoordinate(15, 6, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x6.c", "road");
    setCoordinate(16, 6, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x6.c", "road");

    setCoordinate(12, 5, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x5.c", "road");
    setCoordinate(13, 5, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x5.c", "road");
    setCoordinate(14, 5, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x5.c", "road");
    setCoordinate(15, 5, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x5.c", "road");
    setCoordinate(16, 5, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x5.c", "road");

    setCoordinate(12, 4, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x4.c", "road");
    setCoordinate(13, 4, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x4.c", "road");
    setCoordinate(14, 4, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x4.c", "road");
    setCoordinate(15, 4, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x4.c", "road");
    setCoordinate(16, 4, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x4.c", "road");

    setCoordinate(12, 3, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x3.c", "road");
    setCoordinate(13, 3, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x3.c", "road");
    setCoordinate(14, 3, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x3.c", "road");
    setCoordinate(15, 3, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x3.c", "road");
    setCoordinate(16, 3, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x3.c", "road");

    setCoordinate(12, 2, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x2.c", "road");
    setCoordinate(13, 2, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x2.c", "road");
    setCoordinate(14, 2, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x2.c", "road");
    setCoordinate(15, 2, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x2.c", "road");
    setCoordinate(16, 2, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x2.c", "road");

    setCoordinate(12, 1, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x1.c", "road");
    setCoordinate(13, 1, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x1.c", "road");
    setCoordinate(14, 1, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x1.c", "road");
    setCoordinate(15, 1, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x1.c", "road");
    setCoordinate(16, 1, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x1.c", "road");

    setCoordinate(12, 0, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/12x0.c", "road");
    setCoordinate(13, 0, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/13x0.c", "road");
    setCoordinate(14, 0, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/14x0.c", "road");
    setCoordinate(15, 0, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/15x0.c", "road");
    setCoordinate(16, 0, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/16x0.c", "road");

    setCoordinate(11, 9, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/11x9.c", "path");
    setCoordinate(10, 9, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/10x9.c", "path");
    setCoordinate(9, 9, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/9x9.c", "room");
    setCoordinate(11, 7, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/11x7.c", "path");
    setCoordinate(10, 7, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/10x7.c", "path");
    setCoordinate(9, 7, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/9x7.c", "room");
    setCoordinate(11, 5, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/11x5.c", "path");
    setCoordinate(10, 5, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/10x5.c", "path");
    setCoordinate(9, 5, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/9x5.c", "room");
    setCoordinate(11, 3, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/11x3.c", "path");
    setCoordinate(10, 3, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/10x3.c", "path");
    setCoordinate(9, 3, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/9x3.c", "room");
    setCoordinate(11, 1, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/11x1.c", "path");
    setCoordinate(10, 1, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/10x1.c", "path");
    setCoordinate(9, 1, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/9x1.c", "room");

    setCoordinate(17, 8, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/17x8.c", "path");
    setCoordinate(18, 8, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/18x8.c", "room");
    setCoordinate(17, 6, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/17x6.c", "path");
    setCoordinate(18, 6, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/18x6.c", "room");
    setCoordinate(17, 4, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/17x4.c", "path");
    setCoordinate(18, 4, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/18x4.c", "room");
    setCoordinate(17, 2, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/17x2.c", "path");
    setCoordinate(18, 2, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/18x2.c", "room");
    setCoordinate(17, 0, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/17x0.c", "path");
    setCoordinate(18, 0, "/areas/northern-road/ethyl-corridor/arthellyn-false-passes/18x0.c", "room");
}

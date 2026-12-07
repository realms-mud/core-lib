//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("willowweir-south-creek", "temperate",
        1472, 275, 80, 0);
    setRegionName("Willowweir South Creek Road");
    setRegionType("rural");
    setRegionLevel(3);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x9.c", "south",
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x0.c");

    setCoordinate(12, 0,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x0.c", "road");
    setCoordinate(8, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/8x1.c", "road");
    setCoordinate(9, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/9x1.c", "road");
    setCoordinate(10, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/10x1.c", "road");
    setCoordinate(11, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/11x1.c", "road");
    setCoordinate(12, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x1.c", "road");
    setCoordinate(8, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/8x2.c", "road");
    setCoordinate(9, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/9x2.c", "road");
    setCoordinate(10, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/10x2.c", "road");
    setCoordinate(11, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/11x2.c", "road");
    setCoordinate(12, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x2.c", "road");
    setCoordinate(13, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x2.c", "road");
    setCoordinate(9, 3,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/9x3.c", "road");
    setCoordinate(10, 3,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/10x3.c", "road");
    setCoordinate(11, 3,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/11x3.c", "road");
    setCoordinate(12, 3,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x3.c", "road");
    setCoordinate(13, 3,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x3.c", "road");
    setCoordinate(9, 4,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/9x4.c", "road");
    setCoordinate(10, 4,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/10x4.c", "road");
    setCoordinate(11, 4,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/11x4.c", "road");
    setCoordinate(12, 4,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x4.c", "road");
    setCoordinate(13, 4,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x4.c", "road");
    setCoordinate(14, 4,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x4.c", "road");
    setCoordinate(10, 5,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/10x5.c", "road");
    setCoordinate(11, 5,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/11x5.c", "road");
    setCoordinate(12, 5,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x5.c", "road");
    setCoordinate(13, 5,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x5.c", "road");
    setCoordinate(14, 5,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x5.c", "road");
    setCoordinate(10, 6,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/10x6.c", "road");
    setCoordinate(11, 6,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/11x6.c", "road");
    setCoordinate(12, 6,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x6.c", "road");
    setCoordinate(13, 6,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x6.c", "road");
    setCoordinate(14, 6,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x6.c", "road");
    setCoordinate(15, 6,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/15x6.c", "road");
    setCoordinate(11, 7,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/11x7.c", "road");
    setCoordinate(12, 7,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x7.c", "road");
    setCoordinate(13, 7,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x7.c", "road");
    setCoordinate(14, 7,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x7.c", "road");
    setCoordinate(15, 7,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/15x7.c", "road");
    setCoordinate(11, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/11x8.c", "road");
    setCoordinate(12, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/12x8.c", "road");
    setCoordinate(13, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x8.c", "road");
    setCoordinate(14, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x8.c", "road");
    setCoordinate(15, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/15x8.c", "road");
    setCoordinate(16, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/16x8.c", "road");
    setCoordinate(13, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/13x9.c", "road");
    setCoordinate(14, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x9.c", "road");
    setCoordinate(15, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/15x9.c", "road");
    setCoordinate(16, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/16x9.c", "road");
    setCoordinate(7, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/7x2.c", "crofts");
    setCoordinate(6, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/6x2.c", "crofts");
    setCoordinate(5, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/5x2.c", "crofts");
    setCoordinate(4, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/4x2.c", "crofts");
    setCoordinate(4, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/4x1.c", "crofts");
    setCoordinate(5, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/5x1.c", "crofts");
    setCoordinate(6, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/6x1.c", "crofts");
    setCoordinate(7, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/7x1.c", "crofts");
    setCoordinate(4, 3,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/4x3.c", "crofts");
    setCoordinate(5, 3,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/5x3.c", "crofts");
    setCoordinate(17, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x9.c", "waystation");
    setCoordinate(18, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x9.c", "waystation");
    setCoordinate(19, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/19x9.c", "waystation");
    setCoordinate(20, 9,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/20x9.c", "waystation");
    setCoordinate(20, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/20x8.c", "waystation");
    setCoordinate(19, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/19x8.c", "waystation");
    setCoordinate(18, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x8.c", "waystation");
    setCoordinate(17, 8,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x8.c", "waystation");
    setCoordinate(14, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/14x2.c", "old track");
    setCoordinate(15, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/15x2.c", "old track");
    setCoordinate(16, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/16x2.c", "old track");
    setCoordinate(17, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x2.c", "old track");
    setCoordinate(18, 2,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x2.c", "old track");
    setCoordinate(18, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/18x1.c", "old track");
    setCoordinate(17, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-south-creek-road/17x1.c", "old track");
}

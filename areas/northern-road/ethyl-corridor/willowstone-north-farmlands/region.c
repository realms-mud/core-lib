//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("willowstone-farmlands", "temperate",
        1470, 255, 90, 0);
    setRegionName("Willowstone North Farmlands");
    setRegionType("rural");
    setRegionLevel(3);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x9.c", "south",
        "/areas/northern-road/ethyl-corridor/ethyl-tirath-northern-vale/12x0.c");

    setCoordinate(12, 0,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x0.c", "road");
    setCoordinate(12, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x1.c", "road");
    setCoordinate(13, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x9.c", "road");
    setCoordinate(14, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x9.c", "road");
    setCoordinate(15, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x9.c", "road");
    setCoordinate(16, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/16x9.c", "road");
    setCoordinate(16, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/16x8.c", "road");
    setCoordinate(15, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x8.c", "road");
    setCoordinate(14, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x8.c", "road");
    setCoordinate(13, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x8.c", "road");
    setCoordinate(12, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x8.c", "road");
    setCoordinate(11, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x8.c", "road");
    setCoordinate(11, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x7.c", "road");
    setCoordinate(12, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x7.c", "road");
    setCoordinate(13, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x7.c", "road");
    setCoordinate(14, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x7.c", "road");
    setCoordinate(15, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x7.c", "road");
    setCoordinate(15, 6,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x6.c", "road");
    setCoordinate(14, 6,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x6.c", "road");
    setCoordinate(13, 6,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x6.c", "road");
    setCoordinate(12, 6,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x6.c", "road");
    setCoordinate(11, 6,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x6.c", "road");
    setCoordinate(10, 6,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/10x6.c", "road");
    setCoordinate(10, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/10x5.c", "road");
    setCoordinate(11, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x5.c", "road");
    setCoordinate(12, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x5.c", "road");
    setCoordinate(13, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x5.c", "road");
    setCoordinate(14, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x5.c", "road");
    setCoordinate(14, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/14x4.c", "road");
    setCoordinate(13, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x4.c", "road");
    setCoordinate(12, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x4.c", "road");
    setCoordinate(11, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x4.c", "road");
    setCoordinate(10, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/10x4.c", "road");
    setCoordinate(9, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/9x4.c", "road");
    setCoordinate(9, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/9x3.c", "road");
    setCoordinate(10, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/10x3.c", "road");
    setCoordinate(11, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x3.c", "road");
    setCoordinate(12, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x3.c", "road");
    setCoordinate(13, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x3.c", "road");
    setCoordinate(13, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/13x2.c", "road");
    setCoordinate(12, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/12x2.c", "road");
    setCoordinate(11, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x2.c", "road");
    setCoordinate(10, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/10x2.c", "road");
    setCoordinate(9, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/9x2.c", "road");
    setCoordinate(8, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/8x2.c", "road");
    setCoordinate(8, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/8x1.c", "road");
    setCoordinate(9, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/9x1.c", "road");
    setCoordinate(10, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/10x1.c", "road");
    setCoordinate(11, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/11x1.c", "road");

    setCoordinate(7, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/7x2.c", "croft");
    setCoordinate(6, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/6x2.c", "croft");
    setCoordinate(5, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/5x2.c", "croft");
    setCoordinate(4, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/4x2.c", "croft");
    setCoordinate(4, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/4x1.c", "croft");
    setCoordinate(5, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/5x1.c", "croft");
    setCoordinate(6, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/6x1.c", "croft");
    setCoordinate(7, 1,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/7x1.c", "croft");
    setCoordinate(4, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/4x3.c", "croft");
    setCoordinate(5, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/5x3.c", "croft");
    setCoordinate(6, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/6x3.c", "croft");
    setCoordinate(7, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/7x3.c", "croft");
    setCoordinate(4, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/4x4.c", "croft");
    setCoordinate(3, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/3x3.c", "croft");
    setCoordinate(2, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/2x3.c", "croft");
    setCoordinate(2, 2,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/2x2.c", "croft");

    setCoordinate(17, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x9.c", "waystation");
    setCoordinate(18, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/18x9.c", "waystation");
    setCoordinate(19, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/19x9.c", "waystation");
    setCoordinate(20, 9,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/20x9.c", "waystation");
    setCoordinate(20, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/20x8.c", "waystation");
    setCoordinate(19, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/19x8.c", "waystation");
    setCoordinate(18, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/18x8.c", "waystation");
    setCoordinate(17, 8,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x8.c", "waystation");
    setCoordinate(17, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x7.c", "waystation");
    setCoordinate(18, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/18x7.c", "waystation");
    setCoordinate(19, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/19x7.c", "waystation");
    setCoordinate(20, 7,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/20x7.c", "waystation");

    setCoordinate(15, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x5.c", "spring");
    setCoordinate(16, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/16x5.c", "spring");
    setCoordinate(17, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x5.c", "spring");
    setCoordinate(18, 5,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/18x5.c", "spring");
    setCoordinate(18, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/18x4.c", "spring");
    setCoordinate(17, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/17x4.c", "spring");
    setCoordinate(16, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/16x4.c", "spring");
    setCoordinate(15, 4,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x4.c", "spring");
    setCoordinate(15, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/15x3.c", "spring");
    setCoordinate(16, 3,
        "/areas/northern-road/ethyl-corridor/willowstone-north-farmlands/16x3.c", "spring");
}

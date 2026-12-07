//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("arthellyn-foothills", "temperate", 1465, 185, 300, 0);
    setRegionName("Arthellyn Snowmelt Foothills");
    setRegionType("rural");
    setRegionLevel(7);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x9.c",
        "south",
        "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x0.c");
    setExitCoordinate(12, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x0.c", "north");

    setCoordinate(13, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/13x9.c", "road");
    setCoordinate(14, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x9.c", "road");
    setCoordinate(15, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x9.c", "road");
    setCoordinate(16, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x9.c", "road");
    setCoordinate(17, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/17x9.c", "road");
    setCoordinate(18, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x9.c", "road");
    setCoordinate(19, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x9.c", "road");
    setCoordinate(20, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/20x9.c", "road");
    setCoordinate(20, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/20x8.c", "road");
    setCoordinate(19, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x8.c", "road");
    setCoordinate(18, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x8.c", "road");
    setCoordinate(17, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/17x8.c", "road");
    setCoordinate(16, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x8.c", "road");
    setCoordinate(15, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x8.c", "road");
    setCoordinate(14, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x8.c", "road");
    setCoordinate(13, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/13x8.c", "road");
    setCoordinate(12, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x8.c", "road");
    setCoordinate(12, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x7.c", "road");
    setCoordinate(13, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/13x7.c", "road");
    setCoordinate(14, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x7.c", "road");
    setCoordinate(15, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x7.c", "road");
    setCoordinate(16, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x7.c", "road");
    setCoordinate(17, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/17x7.c", "road");
    setCoordinate(18, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x7.c", "road");
    setCoordinate(19, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x7.c", "road");
    setCoordinate(20, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/20x7.c", "road");
    setCoordinate(20, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/20x6.c", "road");
    setCoordinate(19, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x6.c", "road");
    setCoordinate(18, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x6.c", "road");
    setCoordinate(17, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/17x6.c", "road");
    setCoordinate(16, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x6.c", "road");
    setCoordinate(15, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x6.c", "road");
    setCoordinate(14, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x6.c", "road");
    setCoordinate(13, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/13x6.c", "road");
    setCoordinate(12, 6,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x6.c", "road");
    setCoordinate(12, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x5.c", "road");
    setCoordinate(13, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/13x5.c", "road");
    setCoordinate(14, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x5.c", "road");
    setCoordinate(15, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x5.c", "road");
    setCoordinate(16, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x5.c", "road");
    setCoordinate(16, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x4.c", "road");
    setCoordinate(15, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x4.c", "road");
    setCoordinate(14, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x4.c", "road");
    setCoordinate(13, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/13x4.c", "road");
    setCoordinate(12, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x4.c", "road");
    setCoordinate(12, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x3.c", "road");
    setCoordinate(12, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x2.c", "road");
    setCoordinate(12, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x1.c", "road");

    setCoordinate(11, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/11x9.c", "path");
    setCoordinate(10, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/10x9.c", "path");
    setCoordinate(9, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/9x9.c", "path");
    setCoordinate(8, 9,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/8x9.c", "path");
    setCoordinate(8, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/8x8.c", "path");
    setCoordinate(9, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/9x8.c", "path");
    setCoordinate(10, 8,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/10x8.c", "path");
    setCoordinate(10, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/10x7.c", "path");
    setCoordinate(9, 7,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/9x7.c", "room");
    setCoordinate(17, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/17x5.c", "path");
    setCoordinate(18, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x5.c", "path");
    setCoordinate(19, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x5.c", "path");
    setCoordinate(20, 5,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/20x5.c", "path");
    setCoordinate(20, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/20x4.c", "path");
    setCoordinate(19, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x4.c", "path");
    setCoordinate(18, 4,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x4.c", "path");
    setCoordinate(18, 3,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x3.c", "room");
    setCoordinate(13, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/13x2.c", "path");
    setCoordinate(14, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x2.c", "path");
    setCoordinate(15, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x2.c", "path");
    setCoordinate(16, 2,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x2.c", "path");
    setCoordinate(16, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x1.c", "path");
    setCoordinate(15, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x1.c", "path");
    setCoordinate(14, 1,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x1.c", "path");
    setCoordinate(14, 0,
        "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/14x0.c", "room");
}

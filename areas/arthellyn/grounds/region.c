//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("arthellyn-coast", "temperate", 1495, 190, 150, 1);
    setRegionName("Arthellyn Grounds and Coast Road");
    setRegionType("rural");
    setRegionLevel(8);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(25, 10);

    setEntryCoordinate(0, 4, "/areas/arthellyn/grounds/0x4.c",
        "south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/12x0.c");
    setCoordinate(1, 4, "/areas/arthellyn/grounds/1x4.c", "road");
    setCoordinate(2, 4, "/areas/arthellyn/grounds/2x4.c", "road");
    setCoordinate(3, 4, "/areas/arthellyn/grounds/3x4.c", "road");
    setCoordinate(4, 4, "/areas/arthellyn/grounds/4x4.c", "road");
    setCoordinate(5, 4, "/areas/arthellyn/grounds/5x4.c", "road");
    setCoordinate(6, 4, "/areas/arthellyn/grounds/6x4.c", "road");
    setCoordinate(7, 4, "/areas/arthellyn/grounds/7x4.c", "road");
    setCoordinate(8, 4, "/areas/arthellyn/grounds/8x4.c", "road");
    setCoordinate(9, 4, "/areas/arthellyn/grounds/9x4.c", "road");
    setCoordinate(10, 4, "/areas/arthellyn/grounds/10x4.c", "road");
    setCoordinate(11, 4, "/areas/arthellyn/grounds/11x4.c", "road");
    setCoordinate(12, 4, "/areas/arthellyn/grounds/12x4.c", "road");
    setCoordinate(13, 4, "/areas/arthellyn/grounds/13x4.c", "road");
    setCoordinate(14, 4, "/areas/arthellyn/grounds/14x4.c", "road");
    setCoordinate(15, 4, "/areas/arthellyn/grounds/15x4.c", "road");
    setCoordinate(16, 4, "/areas/arthellyn/grounds/16x4.c", "road");
    setCoordinate(17, 4, "/areas/arthellyn/grounds/17x4.c", "road");
    setCoordinate(18, 4, "/areas/arthellyn/grounds/18x4.c", "road");
    setCoordinate(19, 4, "/areas/arthellyn/grounds/19x4.c", "road");
    setCoordinate(20, 4, "/areas/arthellyn/grounds/20x4.c", "road");
    setCoordinate(21, 4, "/areas/arthellyn/grounds/21x4.c", "road");
    setCoordinate(22, 4, "/areas/arthellyn/grounds/22x4.c", "road");
    setCoordinate(23, 4, "/areas/arthellyn/grounds/23x4.c", "road");
    setExitCoordinate(24, 4, "/areas/arthellyn/grounds/24x4.c",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/12x9.c");

    setCoordinate(4, 3, "/areas/arthellyn/grounds/4x3.c", "signal");
    setCoordinate(4, 2, "/areas/arthellyn/grounds/4x2.c", "lookout");
    setCoordinate(18, 3, "/areas/arthellyn/grounds/18x3.c",
        "bay lookout");
    setCoordinate(19, 3, "/areas/arthellyn/grounds/19x3.c",
        "bay lookout");
    setCoordinate(11, 3, "/areas/arthellyn/grounds/11x3.c", "road");
    setCoordinate(11, 2, "/areas/arthellyn/grounds/11x2.c", "road");
    setCoordinate(11, 1, "/areas/arthellyn/grounds/11x1.c", "road");

    setCoordinate(12, 1, "/areas/arthellyn/grounds/12x1.c", "entry");
    setCoordinate(12, 2, "/areas/arthellyn/grounds/12x2.c", "road");
    setCoordinate(12, 3, "/areas/arthellyn/grounds/12x3.c", "road");
    setCoordinate(13, 1, "/areas/arthellyn/grounds/13x1.c", "cliff path");
    setCoordinate(14, 1, "/areas/arthellyn/grounds/14x1.c", "cliff path");
    setCoordinate(15, 1, "/areas/arthellyn/grounds/15x1.c", "cliff path");
    setCoordinate(16, 1, "/areas/arthellyn/grounds/16x1.c", "cliff path");
    setCoordinate(17, 1, "/areas/arthellyn/grounds/17x1.c", "cliff path");
    setCoordinate(18, 1, "/areas/arthellyn/grounds/18x1.c", "cliff path");
    setCoordinate(19, 1, "/areas/arthellyn/grounds/19x1.c", "cliff path");
    setCoordinate(20, 1, "/areas/arthellyn/grounds/20x1.c", "cliff path");
    setCoordinate(21, 1, "/areas/arthellyn/grounds/21x1.c", "cliff path");
    setCoordinate(21, 2, "/areas/arthellyn/grounds/21x2.c", "lift platform");
    setCoordinate(22, 1, "/areas/arthellyn/grounds/22x1.c", "falls overlook");
    setCoordinate(17, 2, "/areas/arthellyn/grounds/17x2.c", "spring ledge");
    setCoordinate(18, 2, "/areas/arthellyn/grounds/18x2.c", "pool shelf");
    setCoordinate(22, 2, "/areas/arthellyn/grounds/22x2.c", "cliff stairs");
    setCoordinate(22, 3, "/areas/arthellyn/grounds/22x3.c", "pool");

    setCoordinate(4, 5, "/areas/arthellyn/grounds/4x5.c", "village");
    setCoordinate(3, 5, "/areas/arthellyn/grounds/3x5.c", "village");
    setCoordinate(5, 5, "/areas/arthellyn/grounds/5x5.c", "village");
    setCoordinate(4, 6, "/areas/arthellyn/grounds/4x6.c", "village");
    setCoordinate(5, 6, "/areas/arthellyn/grounds/5x6.c", "village");
    setCoordinate(6, 5, "/areas/arthellyn/grounds/6x5.c", "village");
    setCoordinate(6, 6, "/areas/arthellyn/grounds/6x6.c", "village");
    setCoordinate(3, 6, "/areas/arthellyn/grounds/3x6.c", "village");
    setCoordinate(5, 7, "/areas/arthellyn/grounds/5x7.c", "garden");

    setCoordinate(20, 5, "/areas/arthellyn/grounds/20x5.c", "dock path");
    setCoordinate(21, 5, "/areas/arthellyn/grounds/21x5.c", "dock path");
    setCoordinate(20, 6, "/areas/arthellyn/grounds/20x6.c", "harbour");
    setCoordinate(21, 6, "/areas/arthellyn/grounds/21x6.c", "harbour");
    setCoordinate(22, 6, "/areas/arthellyn/grounds/22x6.c", "harbour");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("ethyl-tirath-open-meadows", "temperate",
        1485, 115, 75, 0);
    setRegionName("Ethyl Tirath Open Meadows");
    setRegionType("rural");
    setRegionLevel(6);
    setSettlementChance(-1);
    setDimensions(25, 10);

    setEntryCoordinate(12, 9,
        "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x9.c", "south",
        "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/12x0.c");

    setCoordinate(13, 9, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x9.c", "road");
    setCoordinate(14, 9, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x9.c", "road");
    setCoordinate(15, 9, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x9.c", "road");
    setCoordinate(16, 9, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x9.c", "road");
    setCoordinate(12, 8, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x8.c", "road");
    setCoordinate(13, 8, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x8.c", "road");
    setCoordinate(14, 8, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x8.c", "road");
    setCoordinate(15, 8, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x8.c", "road");
    setCoordinate(16, 8, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x8.c", "road");
    setCoordinate(12, 7, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x7.c", "road");
    setCoordinate(13, 7, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x7.c", "road");
    setCoordinate(14, 7, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x7.c", "road");
    setCoordinate(15, 7, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x7.c", "road");
    setCoordinate(16, 7, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x7.c", "road");
    setCoordinate(12, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x6.c", "road");
    setCoordinate(13, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x6.c", "road");
    setCoordinate(14, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x6.c", "road");
    setCoordinate(15, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x6.c", "road");
    setCoordinate(16, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x6.c", "road");
    setCoordinate(12, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x5.c", "road");
    setCoordinate(13, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x5.c", "road");
    setCoordinate(14, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x5.c", "road");
    setCoordinate(15, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x5.c", "road");
    setCoordinate(16, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x5.c", "road");
    setCoordinate(12, 4, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x4.c", "road");
    setCoordinate(13, 4, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x4.c", "road");
    setCoordinate(14, 4, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x4.c", "road");
    setCoordinate(15, 4, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x4.c", "road");
    setCoordinate(16, 4, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x4.c", "road");
    setCoordinate(12, 3, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x3.c", "road");
    setCoordinate(13, 3, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x3.c", "road");
    setCoordinate(14, 3, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x3.c", "road");
    setCoordinate(15, 3, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x3.c", "road");
    setCoordinate(16, 3, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x3.c", "road");
    setCoordinate(12, 2, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x2.c", "road");
    setCoordinate(13, 2, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x2.c", "road");
    setCoordinate(14, 2, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x2.c", "road");
    setCoordinate(15, 2, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x2.c", "road");
    setCoordinate(16, 2, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x2.c", "road");
    setCoordinate(12, 1, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x1.c", "road");
    setCoordinate(13, 1, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x1.c", "road");
    setCoordinate(14, 1, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x1.c", "road");
    setCoordinate(15, 1, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x1.c", "road");
    setCoordinate(16, 1, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x1.c", "road");
    setCoordinate(12, 0, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/12x0.c", "exit");
    setCoordinate(13, 0, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/13x0.c", "road");
    setCoordinate(14, 0, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/14x0.c", "road");
    setCoordinate(15, 0, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/15x0.c", "road");
    setCoordinate(16, 0, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/16x0.c", "road");

    setCoordinate(11, 8, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/11x8.c", "path");
    setCoordinate(10, 8, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/10x8.c", "room");
    setCoordinate(9, 8, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x8.c", "path");
    setCoordinate(9, 7, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x7.c", "path");
    setCoordinate(8, 7, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x7.c", "room");
    setCoordinate(8, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x6.c", "path");
    setCoordinate(7, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/7x6.c", "landmark");
    setCoordinate(7, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/7x5.c", "room");
    setCoordinate(8, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x5.c", "path");
    setCoordinate(17, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/17x6.c", "path");
    setCoordinate(18, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/18x6.c", "path");
    setCoordinate(19, 6, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/19x6.c", "path");
    setCoordinate(19, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/19x5.c", "landmark");
    setCoordinate(20, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/20x5.c", "room");
    setCoordinate(11, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/11x5.c", "path");
    setCoordinate(10, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/10x5.c", "room");
    setCoordinate(9, 5, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x5.c", "path");
    setCoordinate(9, 4, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x4.c", "path");
    setCoordinate(8, 4, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x4.c", "landmark");
    setCoordinate(17, 3, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/17x3.c", "path");
    setCoordinate(18, 3, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/18x3.c", "path");
    setCoordinate(19, 3, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/19x3.c", "path");
    setCoordinate(19, 2, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/19x2.c", "path");
    setCoordinate(20, 2, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/20x2.c", "landmark");
    setCoordinate(11, 1, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/11x1.c", "path");
    setCoordinate(10, 1, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/10x1.c", "path");
    setCoordinate(9, 1, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x1.c", "path");
    setCoordinate(9, 0, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/9x0.c", "path");
    setCoordinate(8, 0, "/areas/northern-road/ethyl-corridor/ethyl-tirath-open-meadows/8x0.c", "landmark");
}

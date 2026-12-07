//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("ethyl-tirath-uplands", "temperate",
        1482, 130, 150, 0);
    setRegionName("Ethyl-Tirath Vale Approach");
    setRegionType("rural");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(25, 10);

    setEntryCoordinate(12, 9, "/areas/ethyl-tirath/approach/12x9.c",
        "south", "/areas/northern-road/ethyl-corridor/ashgate-ford/12x0.c");
    setCoordinate(12, 8,
        "/areas/ethyl-tirath/approach/12x8.c", "road");
    setCoordinate(12, 7,
        "/areas/ethyl-tirath/approach/12x7.c", "road");
    setCoordinate(12, 6,
        "/areas/ethyl-tirath/approach/12x6.c", "road");
    setCoordinate(12, 5,
        "/areas/ethyl-tirath/approach/12x5.c", "road");
    setCoordinate(12, 4,
        "/areas/ethyl-tirath/approach/12x4.c", "road");
    setCoordinate(12, 3,
        "/areas/ethyl-tirath/approach/12x3.c", "road");
    setCoordinate(12, 2,
        "/areas/ethyl-tirath/approach/12x2.c", "road");
    setCoordinate(12, 1,
        "/areas/ethyl-tirath/approach/12x1.c", "road");
    setCoordinate(12, 0,
        "/areas/ethyl-tirath/approach/12x0.c", "entry");

    setCoordinate(11, 6,
        "/areas/ethyl-tirath/approach/11x6.c", "road");
    setCoordinate(10, 6,
        "/areas/ethyl-tirath/approach/10x6.c", "road");
    setCoordinate(9, 6,
        "/areas/ethyl-tirath/approach/9x6.c", "entry");
    setCoordinate(13, 4,
        "/areas/ethyl-tirath/approach/13x4.c", "path");
    setCoordinate(14, 4,
        "/areas/ethyl-tirath/approach/14x4.c", "overlook");
}

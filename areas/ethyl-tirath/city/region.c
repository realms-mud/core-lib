//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("ethyl-tirath-city", "temperate", 1480, 125, 50, 1);
    setRegionName("Ethyl-Tirath");
    setRegionType("city");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(25, 10);

    setEntryCoordinate(12, 9, "/areas/ethyl-tirath/city/12x9.c",
        "south", "/areas/ethyl-tirath/approach/12x0.c");
    setCoordinate(12, 8, "/areas/ethyl-tirath/city/12x8.c", "path");
    setCoordinate(12, 7, "/areas/ethyl-tirath/city/12x7.c", "road");
    setCoordinate(12, 6, "/areas/ethyl-tirath/city/12x6.c", "path");
    setCoordinate(12, 5, "/areas/ethyl-tirath/city/12x5.c", "road");
    setCoordinate(12, 4, "/areas/ethyl-tirath/city/12x4.c", "road");
    setCoordinate(12, 3, "/areas/ethyl-tirath/city/12x3.c", "path");
    setCoordinate(12, 2, "/areas/ethyl-tirath/city/12x2.c", "path");
    setCoordinate(12, 1, "/areas/ethyl-tirath/city/12x1.c", "path");
    setCoordinate(12, 0, "/areas/ethyl-tirath/city/12x0.c", "path");

    setCoordinate(11, 7, "/areas/ethyl-tirath/city/11x7.c", "road");
    setCoordinate(10, 7, "/areas/ethyl-tirath/city/10x7.c", "room");
    setCoordinate(11, 5, "/areas/ethyl-tirath/city/11x5.c", "road");
    setCoordinate(10, 5, "/areas/ethyl-tirath/city/10x5.c", "market");
    setCoordinate(9, 5, "/areas/ethyl-tirath/city/9x5.c", "shop");

    setCoordinate(13, 5, "/areas/ethyl-tirath/city/13x5.c", "road");
    setCoordinate(14, 5, "/areas/ethyl-tirath/city/14x5.c", "road");
    setCoordinate(15, 5, "/areas/ethyl-tirath/city/15x5.c", "road");
    setCoordinate(16, 5, "/areas/ethyl-tirath/city/16x5.c", "road");
    setCoordinate(17, 5, "/areas/ethyl-tirath/city/17x5.c", "road");
    setCoordinate(18, 5, "/areas/ethyl-tirath/city/18x5.c", "dock");
    setCoordinate(18, 6, "/areas/ethyl-tirath/city/18x6.c", "path");

    setCoordinate(11, 4, "/areas/ethyl-tirath/city/11x4.c", "market");
    setCoordinate(10, 4, "/areas/ethyl-tirath/city/10x4.c", "market");
    setCoordinate(13, 4, "/areas/ethyl-tirath/city/13x4.c", "path");
    setCoordinate(14, 4, "/areas/ethyl-tirath/city/14x4.c", "civic");

    setCoordinate(13, 2, "/areas/ethyl-tirath/city/13x2.c", "road");
    setCoordinate(14, 2, "/areas/ethyl-tirath/city/14x2.c", "home");
    setCoordinate(13, 0, "/areas/ethyl-tirath/city/13x0.c", "path");
    setCoordinate(14, 0, "/areas/ethyl-tirath/city/14x0.c", "overlook");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southern-city", "temperate",
        1537, 360, 20, 1);
    setRegionName("Southern City Copyists' Row");
    setRegionType("city");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(4, 2);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/southern-city/copyists-row/0x0.c", "south",
        "/areas/eledhel/southern-city/2x5.c");

    setCoordinate(1, 0,
        "/areas/eledhel/southern-city/copyists-row/1x0.c", "none");
    setCoordinate(2, 0,
        "/areas/eledhel/southern-city/copyists-row/2x0.c", "none");
    setCoordinate(0, 1,
        "/areas/eledhel/southern-city/copyists-row/0x1.c", "none");
    setCoordinate(1, 1,
        "/areas/eledhel/southern-city/copyists-row/1x1.c", "none");
    setCoordinate(2, 1,
        "/areas/eledhel/southern-city/copyists-row/2x1.c", "none");
    setCoordinate(3, 1,
        "/areas/eledhel/southern-city/copyists-row/3x1.c", "none");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southern-city", "temperate",
        1537, 360, 20, 1);
    setRegionName("The Southern Cistern");
    setRegionType("cave");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(5, 5);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/under-city/southern-cistern/0x2.c", "up",
        "/areas/eledhel/southern-city/church-of-ilyrth/1x3.c");

    setCoordinate(0, 0,
        "/areas/eledhel/under-city/southern-cistern/0x0.c", "none");
    setCoordinate(0, 1,
        "/areas/eledhel/under-city/southern-cistern/0x1.c", "none");
    setCoordinate(0, 2,
        "/areas/eledhel/under-city/southern-cistern/0x2.c", "none");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southern-city", "temperate",
        1537, 360, 20, 1);
    setRegionName("Southern City Physic Garden");
    setRegionType("city");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(2, 2);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/southern-city/physic-garden/0x0.c", "south",
        "/areas/eledhel/southern-city/3x5.c");

    setCoordinate(1, 0,
        "/areas/eledhel/southern-city/physic-garden/1x0.c", "none");
    setCoordinate(1, 1,
        "/areas/eledhel/southern-city/physic-garden/1x1.c", "none");
}

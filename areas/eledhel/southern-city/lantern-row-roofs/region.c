//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southern-city", "temperate",
        1537, 360, 20, 1);
    setRegionName("Lantern Row Rooftops");
    setRegionType("city");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(2, 2);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/southern-city/lantern-row-roofs/0x0.c", "down",
        "/areas/eledhel/southern-city/18x2.c");

    setCoordinate(1, 0,
        "/areas/eledhel/southern-city/lantern-row-roofs/1x0.c", "none");
    setCoordinate(1, 1,
        "/areas/eledhel/southern-city/lantern-row-roofs/1x1.c", "none");
    setCoordinate(0, 1,
        "/areas/eledhel/southern-city/lantern-row-roofs/0x1.c", "none");
}

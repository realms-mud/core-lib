//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southern-city", "temperate",
        1537, 360, 20, 1);
    setRegionName("Eledhel Monastic Training Hall");
    setRegionType("city");
    setRegionLevel(1);
    setDimensions(5, 5);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/southern-city/monk-hall/0x0.c", "southwest",
        "/areas/eledhel/southern-city/11x5.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-oeldhen", "temperate", 1535, 360, 225, 0);
    setRegionName("Oeldhen Ice House");
    setRegionType("rural");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(3, 1);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/estates/oeldhen/ice-house/0x0.c", "south",
        "/areas/eledhel/estates/oeldhen/grounds/3x2.c");

    setCoordinate(0, 0,
        "/areas/eledhel/estates/oeldhen/ice-house/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/estates/oeldhen/ice-house/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/estates/oeldhen/ice-house/2x0.c", "room");
}

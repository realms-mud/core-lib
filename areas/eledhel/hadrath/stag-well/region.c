//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("hadrath-stag-well", "temperate", 1538, 422, 190, 0);
    setRegionName("Stag's Well");
    setRegionType("rural");
    setRegionLevel(2);
    asManualRegion();
    setDimensions(2, 2);
    setCoordinate(0, 0,
        "/areas/eledhel/hadrath/stag-well/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/hadrath/stag-well/1x0.c", "room");
    setCoordinate(0, 1,
        "/areas/eledhel/hadrath/stag-well/0x1.c", "room");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("hadrath-muster-ground", "temperate",
        1530, 425, 155, 0);
    setRegionName("Old Muster Ground");
    setRegionType("rural");
    setRegionLevel(5);
    asManualRegion();
    setDimensions(3, 3);
    setCoordinate(0, 0,
        "/areas/eledhel/hadrath/old-muster-ground/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/hadrath/old-muster-ground/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/hadrath/old-muster-ground/2x0.c", "room");
    setCoordinate(0, 1,
        "/areas/eledhel/hadrath/old-muster-ground/0x1.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/hadrath/old-muster-ground/1x1.c", "room");
    setCoordinate(1, 2,
        "/areas/eledhel/hadrath/old-muster-ground/1x2.c", "room");
    setCoordinate(2, 2,
        "/areas/eledhel/hadrath/old-muster-ground/2x2.c", "room");
}

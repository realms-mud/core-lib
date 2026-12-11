//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("hadrath-millward", "temperate", 1535, 420, 130, 0);
    setRegionName("Millward Mill");
    setRegionType("rural");
    setRegionLevel(3);
    asManualRegion();
    setDimensions(2, 2);
    setCoordinate(0, 0,
        "/areas/eledhel/hadrath/millward/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/hadrath/millward/1x0.c", "room");
    setCoordinate(0, 1,
        "/areas/eledhel/hadrath/millward/0x1.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/hadrath/millward/1x1.c", "room");
}

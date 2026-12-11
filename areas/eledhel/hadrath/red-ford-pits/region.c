//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("hadrath-red-ford", "temperate", 1528, 430, 110, 0);
    setRegionName("Red Ford Pits");
    setRegionType("rural");
    setRegionLevel(3);
    asManualRegion();
    setDimensions(3, 2);
    setCoordinate(0, 0,
        "/areas/eledhel/hadrath/red-ford-pits/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/hadrath/red-ford-pits/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/hadrath/red-ford-pits/2x0.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/hadrath/red-ford-pits/1x1.c", "room");
    setCoordinate(2, 1,
        "/areas/eledhel/hadrath/red-ford-pits/2x1.c", "room");
}

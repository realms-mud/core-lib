//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("hadrath-west-watchtower", "temperate",
        1515, 410, 380, 0);
    setRegionName("West Watchtower");
    setRegionType("rural");
    setRegionLevel(5);
    asManualRegion();
    setDimensions(3, 3);
    setCoordinate(0, 0,
        "/areas/eledhel/hadrath/west-watchtower/0x0.c", "room");
    setCoordinate(1, 0,
        "/areas/eledhel/hadrath/west-watchtower/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/hadrath/west-watchtower/2x0.c", "room");
    setCoordinate(0, 1,
        "/areas/eledhel/hadrath/west-watchtower/0x1.c", "entry");
    setCoordinate(1, 1,
        "/areas/eledhel/hadrath/west-watchtower/1x1.c", "room");
    setCoordinate(2, 1,
        "/areas/eledhel/hadrath/west-watchtower/2x1.c", "room");
    setCoordinate(0, 2,
        "/areas/eledhel/hadrath/west-watchtower/0x2.c", "room");
    setCoordinate(1, 2,
        "/areas/eledhel/hadrath/west-watchtower/1x2.c", "room");
    setCoordinate(2, 2,
        "/areas/eledhel/hadrath/west-watchtower/2x2.c", "room");
}

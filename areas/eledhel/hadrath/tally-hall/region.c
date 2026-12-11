//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("hadrath-tally-hall", "temperate", 1535, 420, 160, 0);
    setRegionName("Hadrath Tally Hall");
    setRegionType("keep");
    setRegionLevel(4);
    asManualRegion();
    setDimensions(3, 2);
    setCoordinate(0, 0,
        "/areas/eledhel/hadrath/tally-hall/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/hadrath/tally-hall/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/hadrath/tally-hall/2x0.c", "room");
    setCoordinate(0, 1,
        "/areas/eledhel/hadrath/tally-hall/0x1.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/hadrath/tally-hall/1x1.c", "room");
    setCoordinate(2, 1,
        "/areas/eledhel/hadrath/tally-hall/2x1.c", "room");
}

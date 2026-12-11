//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("north-gate-lead-cut", "temperate", 1480, 205, 350, 0);
    asManualRegion();
    setRegionName("The Lead Cut");
    setRegionType("cave");
    setRegionLevel(2);
    setDimensions(4, 2);

    setEntryCoordinate(0, 0,
        "/areas/northern-road/north-gate/lead-cut/0x0.c", "north",
        "/areas/northern-road/north-gate/12x5.c");
    setCoordinate(1, 0,
        "/areas/northern-road/north-gate/lead-cut/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/northern-road/north-gate/lead-cut/2x0.c", "room");
    setCoordinate(3, 0,
        "/areas/northern-road/north-gate/lead-cut/3x0.c", "room");
    setCoordinate(1, 1,
        "/areas/northern-road/north-gate/lead-cut/1x1.c", "room");
    setCoordinate(2, 1,
        "/areas/northern-road/north-gate/lead-cut/2x1.c", "room");
    setCoordinate(3, 1,
        "/areas/northern-road/north-gate/lead-cut/3x1.c", "room");
}

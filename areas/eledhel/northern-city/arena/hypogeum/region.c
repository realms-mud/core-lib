//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-northern-city", "temperate",
        1534, 350, 25, 1);
    asManualRegion();
    setRegionName("Arena Hypogeum");
    setRegionType("stone keep");
    setRegionLevel(1);
    setDimensions(5, 1);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/northern-city/arena/hypogeum/0x0.c",
        "up", "/areas/eledhel/northern-city/arena/3x2.c");

    setCoordinate(0, 0,
        "/areas/eledhel/northern-city/arena/hypogeum/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/northern-city/arena/hypogeum/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/northern-city/arena/hypogeum/2x0.c", "room");
    setCoordinate(3, 0,
        "/areas/eledhel/northern-city/arena/hypogeum/3x0.c", "room");
    setCoordinate(4, 0,
        "/areas/eledhel/northern-city/arena/hypogeum/4x0.c", "room");
}

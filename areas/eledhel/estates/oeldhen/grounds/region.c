//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-oeldhen", "temperate", 1535, 360, 225, 0);
    setRegionName("House Oeldhen Manor");
    setRegionType("rural");
    setRegionLevel(2);
    setDimensions(5, 5);
    setSettlementChance(-1);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/estates/oeldhen/grounds/0x2.c", "west",
        "/areas/eledhel/southern-rural/4x6.c");

    setCoordinate(0, 2,
        "/areas/eledhel/estates/oeldhen/grounds/0x2.c", "entry");
    setCoordinate(1, 2,
        "/areas/eledhel/estates/oeldhen/grounds/1x2.c", "path");
    setCoordinate(2, 2,
        "/areas/eledhel/estates/oeldhen/grounds/2x2.c", "entry");
    setCoordinate(1, 1,
        "/areas/eledhel/estates/oeldhen/grounds/1x1.c", "room");
    setCoordinate(1, 0,
        "/areas/eledhel/estates/oeldhen/grounds/1x0.c", "room");
    setCoordinate(2, 1,
        "/areas/eledhel/estates/oeldhen/grounds/2x1.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/estates/oeldhen/grounds/2x0.c", "room");
    setCoordinate(3, 2,
        "/areas/eledhel/estates/oeldhen/grounds/3x2.c", "room");
    setCoordinate(4, 2,
        "/areas/eledhel/estates/oeldhen/grounds/4x2.c", "room");
}

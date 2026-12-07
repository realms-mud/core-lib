//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-dalthren", "temperate", 1510, 325, 155, 0);
    setRegionName("Dalthren Manor Interior");
    setRegionType("keep");
    setRegionLevel(3);
    asManualRegion();
    setDimensions(3, 1);
    setSettlementChance(-1);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/estates/dalthren/keep-interior/0x0.c", "west",
        "/areas/eledhel/estates/dalthren/grounds/2x1.c");
    setCoordinate(1, 0,
        "/areas/eledhel/estates/dalthren/keep-interior/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/estates/dalthren/keep-interior/2x0.c", "room");
}

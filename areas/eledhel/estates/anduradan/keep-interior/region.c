//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-anduradan", "temperate", 1515, 330, 120, 0);
    setRegionName("Anduradan Manor Interior");
    setRegionType("keep");
    setRegionLevel(3);
    asManualRegion();
    setDimensions(3, 1);
    setSettlementChance(-1);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/estates/anduradan/keep-interior/0x0.c", "west",
        "/areas/eledhel/estates/anduradan/grounds/2x1.c");
    setCoordinate(1, 0,
        "/areas/eledhel/estates/anduradan/keep-interior/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/estates/anduradan/keep-interior/2x0.c", "room");
}

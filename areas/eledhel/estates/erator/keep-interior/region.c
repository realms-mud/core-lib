//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-erator", "temperate", 1530, 345, 220, 0);
    setRegionName("Erator Keep Interior");
    setRegionType("keep");
    setRegionLevel(2);
    asManualRegion();
    setDimensions(3, 1);
    setSettlementChance(-1);

    setEntryCoordinate(0, 0,
        "/areas/eledhel/estates/erator/keep-interior/0x0.c", "west",
        "/areas/eledhel/estates/erator/grounds/2x1.c");
    setCoordinate(1, 0,
        "/areas/eledhel/estates/erator/keep-interior/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/estates/erator/keep-interior/2x0.c", "room");
}

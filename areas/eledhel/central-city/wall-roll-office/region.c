//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-city", "temperate", 1535, 355, 25, 1);
    setRegionName("Wall Roll Office");
    setRegionType("civic building");
    setRegionLevel(1);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(2, 3);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/central-city/wall-roll-office/0x0.c", "west",
        "/areas/eledhel/central-city/8x4.c");

    setCoordinate(0, 1,
        "/areas/eledhel/central-city/wall-roll-office/0x1.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/central-city/wall-roll-office/1x1.c", "room");
    setCoordinate(1, 2,
        "/areas/eledhel/central-city/wall-roll-office/1x2.c", "room");
}

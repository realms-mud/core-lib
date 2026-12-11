//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-coast", "temperate", 1540, 460, 50, 1);
    setRegionName("The Market Rooftops");
    setRegionType("city");
    setRegionLevel(2);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(3, 2);
    setEntryCoordinate(0, 1,
        "/areas/linwaeth/market-rooftops/0x1.c", "down",
        "/areas/linwaeth/looming-stag/0x0.c");

    setCoordinate(0, 1, "/areas/linwaeth/market-rooftops/0x1.c", "entry");
    setCoordinate(1, 1, "/areas/linwaeth/market-rooftops/1x1.c", "room");
    setCoordinate(1, 0, "/areas/linwaeth/market-rooftops/1x0.c", "room");
    setCoordinate(2, 0, "/areas/linwaeth/market-rooftops/2x0.c", "room");
}

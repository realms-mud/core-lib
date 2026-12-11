//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-coast", "temperate", 1540, 460, 50, 1);
    setRegionName("The South Wall Culvert");
    setRegionType("city");
    setRegionLevel(1);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(3, 1);
    setEntryCoordinate(0, 0,
        "/areas/linwaeth/south-wall-culvert/0x0.c", "down",
        "/areas/linwaeth/11x7.c");

    setCoordinate(0, 0,
        "/areas/linwaeth/south-wall-culvert/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/linwaeth/south-wall-culvert/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/linwaeth/south-wall-culvert/2x0.c", "room");
}

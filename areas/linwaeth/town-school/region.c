//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-inland", "temperate", 1535, 460, 80, 0);
    setRegionName("The Town School");
    setRegionType("brick building");
    setRegionLevel(1);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(2, 1);
    setEntryCoordinate(0, 0,
        "/areas/linwaeth/town-school/0x0.c", "north",
        "/areas/linwaeth/11x5.c");

    setCoordinate(0, 0, "/areas/linwaeth/town-school/0x0.c", "entry");
    setCoordinate(1, 0, "/areas/linwaeth/town-school/1x0.c", "room");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-inland", "temperate", 1535, 460, 80, 0);
    setRegionName("The Werric Chapter House");
    setRegionType("brick building");
    setRegionLevel(2);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(4, 2);
    setEntryCoordinate(3, 0,
        "/areas/linwaeth/werric-chapter-house/3x0.c", "east",
        "/areas/linwaeth/11x4.c");

    setCoordinate(0, 0, "/areas/linwaeth/werric-chapter-house/0x0.c",
        "room");
    setCoordinate(1, 0, "/areas/linwaeth/werric-chapter-house/1x0.c",
        "room");
    setCoordinate(2, 0, "/areas/linwaeth/werric-chapter-house/2x0.c",
        "room");
    setCoordinate(3, 0, "/areas/linwaeth/werric-chapter-house/3x0.c",
        "entry");
    setCoordinate(0, 1, "/areas/linwaeth/werric-chapter-house/0x1.c",
        "room");
    setCoordinate(1, 1, "/areas/linwaeth/werric-chapter-house/1x1.c",
        "room");
    setCoordinate(2, 1, "/areas/linwaeth/werric-chapter-house/2x1.c",
        "room");
    setCoordinate(3, 1, "/areas/linwaeth/werric-chapter-house/3x1.c",
        "room");
}

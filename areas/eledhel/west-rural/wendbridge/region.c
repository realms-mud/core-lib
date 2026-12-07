//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("west-wendbridge", "temperate", 1512, 360, 180, 0);
    setRegionName("Wendbridge Crown Waystation");
    setRegionType("wooden building");
    setRegionLevel(3);
    asManualRegion();
    setDimensions(1, 3);
    setSettlementChance(-1);

    setEntryCoordinate(0, 0,
        "/areas/eledhel/west-rural/wendbridge/0x0.c", "south",
        "/areas/eledhel/west-rural/14x5.c");
    setCoordinate(0, 1,
        "/areas/eledhel/west-rural/wendbridge/0x1.c", "room");
    setCoordinate(0, 2,
        "/areas/eledhel/west-rural/wendbridge/0x2.c", "room");
}

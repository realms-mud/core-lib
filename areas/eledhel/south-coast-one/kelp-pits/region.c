//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-coast", "temperate", 1540, 460, 50, 1);
    setRegionName("The Kelp Pits");
    setRegionType("rocky shoreline");
    setRegionLevel(1);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(3, 1);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/south-coast-one/kelp-pits/0x0.c", "west",
        "/areas/eledhel/south-coast-one/15x2.c");

    setCoordinate(0, 0,
        "/areas/eledhel/south-coast-one/kelp-pits/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/south-coast-one/kelp-pits/1x0.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/south-coast-one/kelp-pits/2x0.c", "room");
}

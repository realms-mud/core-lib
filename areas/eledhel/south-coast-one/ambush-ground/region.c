//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-coast", "temperate", 1540, 460, 50, 1);
    setRegionName("The Ambush Ground");
    setRegionType("hilly rural");
    setRegionLevel(1);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(2, 2);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/south-coast-one/ambush-ground/0x0.c", "east",
        "/areas/eledhel/south-coast-one/12x4.c");

    setCoordinate(0, 0,
        "/areas/eledhel/south-coast-one/ambush-ground/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/south-coast-one/ambush-ground/1x0.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/south-coast-one/ambush-ground/1x1.c", "room");
}

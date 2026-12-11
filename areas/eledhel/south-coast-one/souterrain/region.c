//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-coast", "temperate", 1540, 460, 50, 1);
    setRegionName("The Souterrain");
    setRegionType("cave");
    setRegionLevel(2);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(3, 2);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/south-coast-one/souterrain/0x0.c", "up",
        "/areas/eledhel/south-coast-one/10x6.c");

    setCoordinate(0, 0,
        "/areas/eledhel/south-coast-one/souterrain/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/south-coast-one/souterrain/1x0.c", "path");
    setCoordinate(2, 0,
        "/areas/eledhel/south-coast-one/souterrain/2x0.c", "room");
    setCoordinate(0, 1,
        "/areas/eledhel/south-coast-one/souterrain/0x1.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/south-coast-one/souterrain/1x1.c", "room");
    setCoordinate(2, 1,
        "/areas/eledhel/south-coast-one/souterrain/2x1.c", "path");
}

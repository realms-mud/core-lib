//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-gundil", "temperate", 1535, 335, 260, 0);
    setRegionName("Gundil Cliff Keep Grounds");
    setRegionType("rural");
    setRegionLevel(3);
    asManualRegion();
    setDimensions(3, 3);
    setSettlementChance(-1);

    setEntryCoordinate(0, 0,
        "/areas/eledhel/estates/gundil/grounds/0x0.c", "west",
        "/areas/northern-road/gundil-coast/gundil-village/4x2.c");
    setCoordinate(0, 1,
        "/areas/eledhel/estates/gundil/grounds/0x1.c", "grounds");
    setCoordinate(0, 2,
        "/areas/eledhel/estates/gundil/grounds/0x2.c", "grounds");

    setCoordinate(1, 0,
        "/areas/eledhel/estates/gundil/grounds/1x0.c", "grounds");
    setCoordinate(1, 1,
        "/areas/eledhel/estates/gundil/grounds/1x1.c", "grounds");
    setCoordinate(1, 2,
        "/areas/eledhel/estates/gundil/grounds/1x2.c", "grounds");

    setCoordinate(2, 0,
        "/areas/eledhel/estates/gundil/grounds/2x0.c", "grounds");
    setCoordinate(2, 1,
        "/areas/eledhel/estates/gundil/grounds/2x1.c", "grounds");
    setCoordinate(2, 2,
        "/areas/eledhel/estates/gundil/grounds/2x2.c", "grounds");
}

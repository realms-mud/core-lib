//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-hador", "temperate", 1520, 370, 135, 0);
    setRegionName("Hador Manor Interior");
    setRegionType("wooden keep");
    setRegionLevel(2);
    setDimensions(5, 5);
    setSettlementChance(-1);
    setEntryCoordinate(2, 0,
        "/areas/eledhel/estates/hador/manor-interior/2x0.c", "south",
        "/areas/eledhel/estates/hador/grounds/3x2.c");

    setCoordinate(2, 0,
        "/areas/eledhel/estates/hador/manor-interior/2x0.c", "entry");
    setCoordinate(2, 1,
        "/areas/eledhel/estates/hador/manor-interior/2x1.c", "path");
    setCoordinate(1, 1,
        "/areas/eledhel/estates/hador/manor-interior/1x1.c", "room");
    setCoordinate(3, 1,
        "/areas/eledhel/estates/hador/manor-interior/3x1.c", "room");
    setCoordinate(2, 2,
        "/areas/eledhel/estates/hador/manor-interior/2x2.c", "room");
}

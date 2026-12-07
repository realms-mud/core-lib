//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-celedrath", "temperate", 1540, 430, 95, 1);
    setRegionName("Celedrath Estate");
    setRegionType("rural");
    setRegionLevel(2);
    setDimensions(5, 5);
    setSettlementChance(-1);
    setCoordinate(0, 2,
        "/areas/eledhel/estates/celedrath/grounds/0x2.c", "entry");
    setCoordinate(1, 2,
        "/areas/eledhel/estates/celedrath/grounds/1x2.c", "path");
    setCoordinate(2, 1,
        "/areas/eledhel/estates/celedrath/grounds/2x1.c", "room");
    setCoordinate(2, 2,
        "/areas/eledhel/estates/celedrath/grounds/2x2.c", "entry");
    setCoordinate(1, 1,
        "/areas/eledhel/estates/celedrath/grounds/1x1.c", "room");
    setCoordinate(3, 2,
        "/areas/eledhel/estates/celedrath/grounds/3x2.c", "room");
}

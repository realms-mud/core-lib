//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("estate-llenwych", "temperate", 1535, 370, 165, 1);
    setRegionName("House Llenwych Manor");
    setRegionType("rural");
    setRegionLevel(2);
    setDimensions(5, 5);
    setSettlementChance(-1);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/estates/llenwych/grounds/0x2.c", "north",
        "/areas/eledhel/south-rural-route-02/12x2.c");

    setCoordinate(0, 2,
        "/areas/eledhel/estates/llenwych/grounds/0x2.c", "entry");
    setCoordinate(1, 2,
        "/areas/eledhel/estates/llenwych/grounds/1x2.c", "path");
    setCoordinate(2, 1,
        "/areas/eledhel/estates/llenwych/grounds/2x1.c", "room");
    setCoordinate(2, 2,
        "/areas/eledhel/estates/llenwych/grounds/2x2.c", "entry");
    setCoordinate(1, 1,
        "/areas/eledhel/estates/llenwych/grounds/1x1.c", "room");
    setCoordinate(3, 2,
        "/areas/eledhel/estates/llenwych/grounds/3x2.c", "room");
}

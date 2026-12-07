//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("west-deep-wilds-one", "temperate", 1500, 345, 420, 0);
    setRegionName("The Long Sink");
    setRegionType("forest");
    setRegionLevel(9);
    asManualRegion();
    setDimensions(5, 3);
    setSettlementChance(-1);
    setCoordinate(0, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-one/0x1.c", "entry");
    setCoordinate(1, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-one/1x1.c", "path");
    setCoordinate(2, 0,
        "/areas/eledhel/west-rural-two/deep-wilds-one/2x0.c", "room");
    setCoordinate(2, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-one/2x1.c", "path");
    setCoordinate(3, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-one/3x1.c", "path");
    setCoordinate(3, 2,
        "/areas/eledhel/west-rural-two/deep-wilds-one/3x2.c", "room");
    setCoordinate(4, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-one/4x1.c", "exit");
}

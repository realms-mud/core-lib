//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("west-deep-wilds-two", "temperate", 1495, 350, 460, 0);
    setRegionName("The Quiet Divide");
    setRegionType("forest");
    setRegionLevel(10);
    asManualRegion();
    setDimensions(5, 3);
    setSettlementChance(-1);
    setCoordinate(0, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-two/0x1.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/west-rural-two/deep-wilds-two/1x0.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-two/1x1.c", "path");
    setCoordinate(2, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-two/2x1.c", "path");
    setCoordinate(3, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-two/3x1.c", "path");
    setCoordinate(3, 2,
        "/areas/eledhel/west-rural-two/deep-wilds-two/3x2.c", "room");
    setCoordinate(4, 1,
        "/areas/eledhel/west-rural-two/deep-wilds-two/4x1.c", "exit");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-inland", "temperate", 1535, 460, 80, 0);
    setRegionName("Kell's Cart Yard");
    setRegionType("wooden building");
    setRegionLevel(2);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(3, 2);
    setEntryCoordinate(0, 0, "/areas/linwaeth/kell-cart-yard/0x0.c",
        "west", "/areas/linwaeth/13x5.c");

    setCoordinate(0, 0, "/areas/linwaeth/kell-cart-yard/0x0.c", "entry");
    setCoordinate(1, 0, "/areas/linwaeth/kell-cart-yard/1x0.c", "room");
    setCoordinate(2, 0, "/areas/linwaeth/kell-cart-yard/2x0.c", "room");
    setCoordinate(0, 1, "/areas/linwaeth/kell-cart-yard/0x1.c", "room");
    setCoordinate(1, 1, "/areas/linwaeth/kell-cart-yard/1x1.c", "room");
    setCoordinate(2, 1, "/areas/linwaeth/kell-cart-yard/2x1.c", "room");
}

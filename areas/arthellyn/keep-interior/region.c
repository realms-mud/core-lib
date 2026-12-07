//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("arthellyn-coast", "temperate", 1495, 190, 150, 1);
    setRegionName("Arthellyn Cliff Residence");
    setRegionType("keep");
    setRegionLevel(8);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(4, 3);

    setEntryCoordinate(0, 1, "/areas/arthellyn/keep-interior/0x1.c",
        "south", "/areas/arthellyn/grounds/12x1.c");
    setCoordinate(1, 1, "/areas/arthellyn/keep-interior/1x1.c", "hall");
    setCoordinate(1, 0, "/areas/arthellyn/keep-interior/1x0.c",
        "memorial");
    setCoordinate(1, 2, "/areas/arthellyn/keep-interior/1x2.c",
        "planning room");
    setCoordinate(2, 1, "/areas/arthellyn/keep-interior/2x1.c",
        "drawing room");
    setCoordinate(3, 1, "/areas/arthellyn/keep-interior/3x1.c",
        "balcony");
    setCoordinate(3, 0, "/areas/arthellyn/keep-interior/3x0.c",
        "balcony");
    setCoordinate(2, 2, "/areas/arthellyn/keep-interior/2x2.c",
        "gallery");
    setCoordinate(3, 2, "/areas/arthellyn/keep-interior/3x2.c",
        "service passage");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("arthellyn-coast", "temperate", 1495, 190, 150, 1);
    setRegionName("Arthellyn Harbour Lift");
    setRegionType("keep");
    setRegionLevel(8);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(2, 3);

    setEntryCoordinate(0, 0,
        "/areas/arthellyn/lift-interior/0x0.c", "west",
        "/areas/arthellyn/grounds/22x6.c");
    setCoordinate(1, 0, "/areas/arthellyn/lift-interior/1x0.c",
        "workshop");
    setCoordinate(0, 1, "/areas/arthellyn/lift-interior/0x1.c", "lift");
    setCoordinate(1, 1, "/areas/arthellyn/lift-interior/1x1.c",
        "counterweight");
    setCoordinate(0, 2, "/areas/arthellyn/lift-interior/0x2.c",
        "upper landing");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    asManualRegion();
    setRegionName("Raider Frontier Enclave");
    setRegionType("forest");
    setDimensions(3, 2);

    setCoordinate(0, 0, "/areas/raider-enclave/0x0.c", "approach");
    setCoordinate(1, 0, "/areas/raider-enclave/1x0.c", "gatehouse");
    setCoordinate(2, 0, "/areas/raider-enclave/2x0.c", "yard");
    setCoordinate(1, 1, "/areas/raider-enclave/1x1.c", "compound");
    setCoordinate(2, 1, "/areas/raider-enclave/2x1.c", "barracks");
}

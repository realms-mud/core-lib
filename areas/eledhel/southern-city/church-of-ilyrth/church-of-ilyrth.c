//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setRegionName("church-of-ilyrth");
    setRegionType("wooden building");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(2, 4);

    setEntryCoordinate(0, 3,
        "/areas/eledhel/southern-city/church-of-ilyrth/0x3.c", "west",
        "/areas/eledhel/southern-city/12x5.c");
    setCoordinate(0, 2,
        "/areas/eledhel/southern-city/church-of-ilyrth/0x2.c", "none");
    setCoordinate(1, 2,
        "/areas/eledhel/southern-city/church-of-ilyrth/1x2.c", "none");
    setCoordinate(1, 3,
        "/areas/eledhel/southern-city/church-of-ilyrth/1x3.c", "none");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("west-smokeback-den", "temperate", 1502, 350, 350, 0);
    setRegionName("Smokeback's limestone den");
    setRegionType("cave");
    setRegionLevel(10);
    setDimensions(5, 5);

    setCoordinate(0, 0,
        "/areas/eledhel/west-rural/smokeback-den/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/west-rural/smokeback-den/1x0.c", "room");
    setCoordinate(1, 1,
        "/areas/eledhel/west-rural/smokeback-den/1x1.c", "path");
    setCoordinate(2, 1,
        "/areas/eledhel/west-rural/smokeback-den/2x1.c", "room");
    setCoordinate(2, 0,
        "/areas/eledhel/west-rural/smokeback-den/2x0.c", "room");
}

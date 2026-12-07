//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southern-city", "temperate",
        1537, 360, 20, 1);
    setRegionName("Southern City Halls of Justice");
    setRegionType("city");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(4, 4);

    setCoordinate(0, 0,
        "/areas/eledhel/southern-city/halls-of-justice/0x0.c", "entry");
    setCoordinate(0, 1,
        "/areas/eledhel/southern-city/halls-of-justice/0x1.c", "court");
    setCoordinate(1, 0,
        "/areas/eledhel/southern-city/halls-of-justice/1x0.c", "records");
    setCoordinate(1, 1,
        "/areas/eledhel/southern-city/halls-of-justice/1x1.c", "staff");
    setCoordinate(0, 2,
        "/areas/eledhel/southern-city/halls-of-justice/0x2.c", "court");
    setCoordinate(1, 2,
        "/areas/eledhel/southern-city/halls-of-justice/1x2.c", "study");
    setCoordinate(2, 0,
        "/areas/eledhel/southern-city/halls-of-justice/2x0.c", "petition");
    setCoordinate(2, 1,
        "/areas/eledhel/southern-city/halls-of-justice/2x1.c", "petition");
    setCoordinate(2, 2,
        "/areas/eledhel/southern-city/halls-of-justice/2x2.c", "records");
    setCoordinate(2, 3,
        "/areas/eledhel/southern-city/halls-of-justice/2x3.c", "records");
    setCoordinate(3, 0,
        "/areas/eledhel/southern-city/halls-of-justice/3x0.c", "staff");
    setCoordinate(3, 1,
        "/areas/eledhel/southern-city/halls-of-justice/3x1.c", "counter");
    setCoordinate(3, 2,
        "/areas/eledhel/southern-city/halls-of-justice/3x2.c", "court");
    setCoordinate(3, 3,
        "/areas/eledhel/southern-city/halls-of-justice/3x3.c", "records");
    setCoordinate(0, 3,
        "/areas/eledhel/southern-city/halls-of-justice/0x3.c", "court");
    setCoordinate(1, 3,
        "/areas/eledhel/southern-city/halls-of-justice/1x3.c", "passage");
}

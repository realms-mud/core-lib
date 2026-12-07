//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southern-city", "temperate",
        1537, 360, 20, 1);
    setRegionName("The Southern Drains of Eledhel");
    setRegionType("cave");
    setRegionLevel(2);
    asManualRegion();
    setDimensions(25, 10);
    setEntryCoordinate(12, 4,
        "/areas/eledhel/under-city/southern-drains/12x4.c", "up",
        "/areas/eledhel/southern-city/halls-of-justice/3x3.c");

    setCoordinate(12, 4,
        "/areas/eledhel/under-city/southern-drains/12x4.c", "none");
    setCoordinate(12, 5,
        "/areas/eledhel/under-city/southern-drains/12x5.c", "none");
    setCoordinate(12, 6,
        "/areas/eledhel/under-city/southern-drains/12x6.c", "none");
    setCoordinate(12, 7,
        "/areas/eledhel/under-city/southern-drains/12x7.c", "none");
    setCoordinate(12, 8,
        "/areas/eledhel/under-city/southern-drains/12x8.c", "none");

    setCoordinate(10, 5,
        "/areas/eledhel/under-city/southern-drains/10x5.c", "none");
    setCoordinate(11, 5,
        "/areas/eledhel/under-city/southern-drains/11x5.c", "none");
    setCoordinate(10, 6,
        "/areas/eledhel/under-city/southern-drains/10x6.c", "none");
    setCoordinate(11, 6,
        "/areas/eledhel/under-city/southern-drains/11x6.c", "none");
    setCoordinate(10, 7,
        "/areas/eledhel/under-city/southern-drains/10x7.c", "none");
    setCoordinate(11, 7,
        "/areas/eledhel/under-city/southern-drains/11x7.c", "none");

    setCoordinate(13, 6,
        "/areas/eledhel/under-city/southern-drains/13x6.c", "none");
    setCoordinate(13, 7,
        "/areas/eledhel/under-city/southern-drains/13x7.c", "none");
    setCoordinate(14, 7,
        "/areas/eledhel/under-city/southern-drains/14x7.c", "none");
    setCoordinate(15, 7,
        "/areas/eledhel/under-city/southern-drains/15x7.c", "none");
    setCoordinate(17, 6,
        "/areas/eledhel/under-city/southern-drains/17x6.c", "none");
    setCoordinate(17, 5,
        "/areas/eledhel/under-city/southern-drains/17x5.c", "none");
    setCoordinate(18, 5,
        "/areas/eledhel/under-city/southern-drains/18x5.c", "none");
    setCoordinate(19, 5,
        "/areas/eledhel/under-city/southern-drains/19x5.c", "none");
    setCoordinate(19, 6,
        "/areas/eledhel/under-city/southern-drains/19x6.c", "none");
    setCoordinate(16, 6,
        "/areas/eledhel/under-city/southern-drains/16x6.c", "none");
    setCoordinate(16, 7,
        "/areas/eledhel/under-city/southern-drains/16x7.c", "none");
    setCoordinate(17, 7,
        "/areas/eledhel/under-city/southern-drains/17x7.c", "none");
    setCoordinate(18, 7,
        "/areas/eledhel/under-city/southern-drains/18x7.c", "none");
    setCoordinate(19, 7,
        "/areas/eledhel/under-city/southern-drains/19x7.c", "none");
    setCoordinate(20, 7,
        "/areas/eledhel/under-city/southern-drains/20x7.c", "none");
    setCoordinate(21, 7,
        "/areas/eledhel/under-city/southern-drains/21x7.c", "none");
    setCoordinate(22, 7,
        "/areas/eledhel/under-city/southern-drains/22x7.c", "none");
    setCoordinate(23, 7,
        "/areas/eledhel/under-city/southern-drains/23x7.c", "none");
    setCoordinate(24, 7,
        "/areas/eledhel/under-city/southern-drains/24x7.c", "none");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southwest-five", "temperate",
        1505, 385, 190, 0);
    setRegionName("Llenadur wool commons");
    setRegionType("rural");
    setRegionLevel(4);
    setDimensions(25, 10);
    setEntryCoordinate(0, 4,
        "/areas/eledhel/southwest-rural-five/0x4.c", "west",
        "/areas/eledhel/south-rural-route-12/24x2.c");

    setCoordinate(0, 4,
        "/areas/eledhel/southwest-rural-five/0x4.c", "entry");
    setCoordinate(1, 4,
        "/areas/eledhel/southwest-rural-five/1x4.c", "path");
    setCoordinate(2, 4,
        "/areas/eledhel/southwest-rural-five/2x4.c", "path");
    setCoordinate(3, 4,
        "/areas/eledhel/southwest-rural-five/3x4.c", "path");
    setCoordinate(4, 4,
        "/areas/eledhel/southwest-rural-five/4x4.c", "path");
    setCoordinate(5, 4,
        "/areas/eledhel/southwest-rural-five/5x4.c", "path");
    setCoordinate(6, 4,
        "/areas/eledhel/southwest-rural-five/6x4.c", "path");
    setCoordinate(7, 4,
        "/areas/eledhel/southwest-rural-five/7x4.c", "path");
    setCoordinate(8, 4,
        "/areas/eledhel/southwest-rural-five/8x4.c", "path");
    setCoordinate(9, 4,
        "/areas/eledhel/southwest-rural-five/9x4.c", "path");
    setCoordinate(10, 4,
        "/areas/eledhel/southwest-rural-five/10x4.c", "path");
    setCoordinate(11, 4,
        "/areas/eledhel/southwest-rural-five/11x4.c", "path");
    setCoordinate(12, 4,
        "/areas/eledhel/southwest-rural-five/12x4.c", "path");
    setCoordinate(12, 5,
        "/areas/eledhel/southwest-rural-five/12x5.c", "path");
    setCoordinate(12, 6,
        "/areas/eledhel/southwest-rural-five/12x6.c", "path");
    setCoordinate(12, 7,
        "/areas/eledhel/southwest-rural-five/12x7.c", "path");
    setCoordinate(12, 8,
        "/areas/eledhel/southwest-rural-five/12x8.c", "path");
    setCoordinate(12, 9,
        "/areas/eledhel/southwest-rural-five/12x9.c", "path");
    setCoordinate(13, 9,
        "/areas/eledhel/southwest-rural-five/13x9.c", "path");
    setCoordinate(14, 9,
        "/areas/eledhel/southwest-rural-five/14x9.c", "exit");
    setCoordinate(13, 4,
        "/areas/eledhel/southwest-rural-five/13x4.c", "path");
    setCoordinate(13, 3,
        "/areas/eledhel/southwest-rural-five/13x3.c", "room");
    setCoordinate(7, 3,
        "/areas/eledhel/southwest-rural-five/7x3.c", "path");
    setCoordinate(8, 3,
        "/areas/eledhel/southwest-rural-five/8x3.c", "path");
    setCoordinate(9, 3,
        "/areas/eledhel/southwest-rural-five/9x3.c", "room");
    setCoordinate(9, 5,
        "/areas/eledhel/southwest-rural-five/9x5.c", "room");
    setCoordinate(4, 3,
        "/areas/eledhel/southwest-rural-five/4x3.c", "path");
    setCoordinate(3, 3,
        "/areas/eledhel/southwest-rural-five/3x3.c", "path");
    setCoordinate(3, 2,
        "/areas/eledhel/southwest-rural-five/3x2.c", "room");
    setCoordinate(14, 8,
        "/areas/eledhel/southwest-rural-five/14x8.c", "path");
    setCoordinate(14, 7,
        "/areas/eledhel/southwest-rural-five/14x7.c", "room");
}

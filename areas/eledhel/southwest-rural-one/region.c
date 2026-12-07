//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-southwest-one", "temperate",
        1525, 365, 280, 0);
    setRegionName("southwest-rural-one");
    setRegionType("hilly rural");
    setRegionLevel(2);
    setDimensions(25, 5);
    setEntryCoordinate(24, 0,
        "/areas/eledhel/southwest-rural-one/24x0.c", "east",
        "/areas/eledhel/southern-rural/0x7.c");

    setCoordinate(0, 2,
        "/areas/eledhel/southwest-rural-one/0x2.c", "exit");
    setCoordinate(0, 3,
        "/areas/eledhel/southwest-rural-one/0x3.c", "path");
    setCoordinate(10, 3,
        "/areas/eledhel/southwest-rural-one/10x3.c", "path");
    setCoordinate(10, 4,
        "/areas/eledhel/southwest-rural-one/10x4.c", "path");
    setCoordinate(11, 3,
        "/areas/eledhel/southwest-rural-one/11x3.c", "room");
    setCoordinate(12, 2,
        "/areas/eledhel/southwest-rural-one/12x2.c", "path");
    setCoordinate(12, 3,
        "/areas/eledhel/southwest-rural-one/12x3.c", "path");
    setCoordinate(13, 1,
        "/areas/eledhel/southwest-rural-one/13x1.c", "room");
    setCoordinate(13, 2,
        "/areas/eledhel/southwest-rural-one/13x2.c", "room");
    setCoordinate(14, 2,
        "/areas/eledhel/southwest-rural-one/14x2.c", "path");
    setCoordinate(15, 0,
        "/areas/eledhel/southwest-rural-one/15x0.c", "exit");
    setCoordinate(15, 1,
        "/areas/eledhel/southwest-rural-one/15x1.c", "room");
    setCoordinate(15, 2,
        "/areas/eledhel/southwest-rural-one/15x2.c", "path");
    setCoordinate(16, 0,
        "/areas/eledhel/southwest-rural-one/16x0.c", "path");
    setCoordinate(16, 1,
        "/areas/eledhel/southwest-rural-one/16x1.c", "path");
    setCoordinate(16, 2,
        "/areas/eledhel/southwest-rural-one/16x2.c", "path");
    setCoordinate(17, 0,
        "/areas/eledhel/southwest-rural-one/17x0.c", "path");
    setCoordinate(18, 0,
        "/areas/eledhel/southwest-rural-one/18x0.c", "path");
    setCoordinate(19, 0,
        "/areas/eledhel/southwest-rural-one/19x0.c", "path");
    setCoordinate(1, 3,
        "/areas/eledhel/southwest-rural-one/1x3.c", "room");
    setCoordinate(20, 0,
        "/areas/eledhel/southwest-rural-one/20x0.c", "path");
    setCoordinate(21, 0,
        "/areas/eledhel/southwest-rural-one/21x0.c", "path");
    setCoordinate(21, 1,
        "/areas/eledhel/southwest-rural-one/21x1.c", "path");
    setCoordinate(22, 0,
        "/areas/eledhel/southwest-rural-one/22x0.c", "path");
    setCoordinate(22, 1,
        "/areas/eledhel/southwest-rural-one/22x1.c", "path");
    setCoordinate(23, 0,
        "/areas/eledhel/southwest-rural-one/23x0.c", "path");
    setCoordinate(23, 1,
        "/areas/eledhel/southwest-rural-one/23x1.c", "path");
    setCoordinate(23, 2,
        "/areas/eledhel/southwest-rural-one/23x2.c", "room");
    setCoordinate(24, 0,
        "/areas/eledhel/southwest-rural-one/24x0.c", "entry");
    setCoordinate(24, 2,
        "/areas/eledhel/southwest-rural-one/24x2.c", "room");
    setCoordinate(2, 3,
        "/areas/eledhel/southwest-rural-one/2x3.c", "path");
    setCoordinate(3, 2,
        "/areas/eledhel/southwest-rural-one/3x2.c", "room");
    setCoordinate(3, 3,
        "/areas/eledhel/southwest-rural-one/3x3.c", "path");
    setCoordinate(3, 4,
        "/areas/eledhel/southwest-rural-one/3x4.c", "path");
    setCoordinate(4, 2,
        "/areas/eledhel/southwest-rural-one/4x2.c", "path");
    setCoordinate(4, 3,
        "/areas/eledhel/southwest-rural-one/4x3.c", "path");
    setCoordinate(4, 4,
        "/areas/eledhel/southwest-rural-one/4x4.c", "path");
    setCoordinate(5, 2,
        "/areas/eledhel/southwest-rural-one/5x2.c", "path");
    setCoordinate(5, 3,
        "/areas/eledhel/southwest-rural-one/5x3.c", "path");
    setCoordinate(6, 3,
        "/areas/eledhel/southwest-rural-one/6x3.c", "path");
    setCoordinate(6, 4,
        "/areas/eledhel/southwest-rural-one/6x4.c", "path");
    setCoordinate(7, 4,
        "/areas/eledhel/southwest-rural-one/7x4.c", "path");
    setCoordinate(8, 4,
        "/areas/eledhel/southwest-rural-one/8x4.c", "path");
    setCoordinate(9, 4,
        "/areas/eledhel/southwest-rural-one/9x4.c", "path");

    // MapIcons
}

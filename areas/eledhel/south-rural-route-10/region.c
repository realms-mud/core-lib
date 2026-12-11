//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-south-route-10", "temperate",
        1535, 400, 80, 0);
    setRegionName("drovers' road to Llenadur");
    setRegionType("rural");
    setRegionLevel(4);
    setDimensions(25, 5);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/south-rural-route-10/0x2.c", "west",
        "/areas/eledhel/south-rural-route-09/24x2.c");
    setCoordinate(1, 2, "/areas/eledhel/south-rural-route-10/1x2.c", "path");
    setCoordinate(2, 2, "/areas/eledhel/south-rural-route-10/2x2.c", "path");
    setCoordinate(3, 2, "/areas/eledhel/south-rural-route-10/3x2.c", "path");
    setCoordinate(4, 2, "/areas/eledhel/south-rural-route-10/4x2.c", "path");
    setCoordinate(5, 2, "/areas/eledhel/south-rural-route-10/5x2.c", "path");
    setCoordinate(6, 2, "/areas/eledhel/south-rural-route-10/6x2.c", "path");
    setCoordinate(7, 2, "/areas/eledhel/south-rural-route-10/7x2.c", "path");
    setCoordinate(8, 2, "/areas/eledhel/south-rural-route-10/8x2.c", "path");
    setCoordinate(9, 2, "/areas/eledhel/south-rural-route-10/9x2.c", "path");
    setCoordinate(10, 2, "/areas/eledhel/south-rural-route-10/10x2.c", "path");
    setCoordinate(11, 2, "/areas/eledhel/south-rural-route-10/11x2.c", "path");
    setCoordinate(12, 2, "/areas/eledhel/south-rural-route-10/12x2.c", "path");
    setCoordinate(13, 2, "/areas/eledhel/south-rural-route-10/13x2.c", "path");
    setCoordinate(14, 2, "/areas/eledhel/south-rural-route-10/14x2.c", "path");
    setCoordinate(15, 2, "/areas/eledhel/south-rural-route-10/15x2.c", "path");
    setCoordinate(16, 2, "/areas/eledhel/south-rural-route-10/16x2.c", "path");
    setCoordinate(17, 2, "/areas/eledhel/south-rural-route-10/17x2.c", "path");
    setCoordinate(18, 2, "/areas/eledhel/south-rural-route-10/18x2.c", "path");
    setCoordinate(19, 2, "/areas/eledhel/south-rural-route-10/19x2.c", "path");
    setCoordinate(20, 2, "/areas/eledhel/south-rural-route-10/20x2.c", "path");
    setCoordinate(21, 2, "/areas/eledhel/south-rural-route-10/21x2.c", "path");
    setCoordinate(22, 2, "/areas/eledhel/south-rural-route-10/22x2.c", "path");
    setCoordinate(23, 2, "/areas/eledhel/south-rural-route-10/23x2.c", "path");
    setExitCoordinate(24, 2,
        "/areas/eledhel/south-rural-route-10/24x2.c", "east");
}

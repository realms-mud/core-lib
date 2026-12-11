//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-south-route-07", "temperate",
        1525, 385, 95, 0);
    setRegionName("Dhorlen ford road");
    setRegionType("rural");
    setRegionLevel(3);
    setDimensions(25, 5);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/south-rural-route-07/0x2.c", "west",
        "/areas/eledhel/south-rural-route-06/24x2.c");
    setCoordinate(1, 2, "/areas/eledhel/south-rural-route-07/1x2.c", "path");
    setCoordinate(2, 2, "/areas/eledhel/south-rural-route-07/2x2.c", "path");
    setCoordinate(3, 2, "/areas/eledhel/south-rural-route-07/3x2.c", "path");
    setCoordinate(4, 2, "/areas/eledhel/south-rural-route-07/4x2.c", "path");
    setCoordinate(5, 2, "/areas/eledhel/south-rural-route-07/5x2.c", "path");
    setCoordinate(6, 2, "/areas/eledhel/south-rural-route-07/6x2.c", "path");
    setCoordinate(7, 2, "/areas/eledhel/south-rural-route-07/7x2.c", "path");
    setCoordinate(8, 2, "/areas/eledhel/south-rural-route-07/8x2.c", "path");
    setCoordinate(9, 2, "/areas/eledhel/south-rural-route-07/9x2.c", "path");
    setCoordinate(10, 2, "/areas/eledhel/south-rural-route-07/10x2.c", "path");
    setCoordinate(11, 2, "/areas/eledhel/south-rural-route-07/11x2.c", "path");
    setCoordinate(12, 2, "/areas/eledhel/south-rural-route-07/12x2.c", "path");
    setCoordinate(13, 2, "/areas/eledhel/south-rural-route-07/13x2.c", "path");
    setCoordinate(14, 2, "/areas/eledhel/south-rural-route-07/14x2.c", "path");
    setCoordinate(15, 2, "/areas/eledhel/south-rural-route-07/15x2.c", "path");
    setCoordinate(16, 2, "/areas/eledhel/south-rural-route-07/16x2.c", "path");
    setCoordinate(17, 2, "/areas/eledhel/south-rural-route-07/17x2.c", "path");
    setCoordinate(18, 2, "/areas/eledhel/south-rural-route-07/18x2.c", "path");
    setCoordinate(19, 2, "/areas/eledhel/south-rural-route-07/19x2.c", "path");
    setCoordinate(20, 2, "/areas/eledhel/south-rural-route-07/20x2.c", "path");
    setCoordinate(21, 2, "/areas/eledhel/south-rural-route-07/21x2.c", "path");
    setCoordinate(22, 2, "/areas/eledhel/south-rural-route-07/22x2.c", "path");
    setCoordinate(23, 2, "/areas/eledhel/south-rural-route-07/23x2.c", "path");
    setExitCoordinate(24, 2,
        "/areas/eledhel/south-rural-route-07/24x2.c", "south");
}

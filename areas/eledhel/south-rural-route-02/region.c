//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-south-route-02", "temperate",
        1534, 365, 115, 0);
    setRegionName("Rhaedhen's northern pasture road");
    setRegionType("rural");
    setRegionLevel(2);
    setDimensions(25, 5);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/south-rural-route-02/0x2.c", "west",
        "/areas/eledhel/south-rural-route-01/24x2.c");
    setCoordinate(1, 2, "/areas/eledhel/south-rural-route-02/1x2.c", "path");
    setCoordinate(2, 2, "/areas/eledhel/south-rural-route-02/2x2.c", "path");
    setCoordinate(3, 2, "/areas/eledhel/south-rural-route-02/3x2.c", "path");
    setCoordinate(4, 2, "/areas/eledhel/south-rural-route-02/4x2.c", "path");
    setCoordinate(5, 2, "/areas/eledhel/south-rural-route-02/5x2.c", "path");
    setCoordinate(6, 2, "/areas/eledhel/south-rural-route-02/6x2.c", "path");
    setCoordinate(7, 2, "/areas/eledhel/south-rural-route-02/7x2.c", "path");
    setCoordinate(8, 2, "/areas/eledhel/south-rural-route-02/8x2.c", "path");
    setCoordinate(9, 2, "/areas/eledhel/south-rural-route-02/9x2.c", "path");
    setCoordinate(10, 2, "/areas/eledhel/south-rural-route-02/10x2.c", "path");
    setCoordinate(11, 2, "/areas/eledhel/south-rural-route-02/11x2.c", "path");
    setCoordinate(12, 2, "/areas/eledhel/south-rural-route-02/12x2.c", "path");
    setCoordinate(13, 2, "/areas/eledhel/south-rural-route-02/13x2.c", "path");
    setCoordinate(14, 2, "/areas/eledhel/south-rural-route-02/14x2.c", "path");
    setCoordinate(15, 2, "/areas/eledhel/south-rural-route-02/15x2.c", "path");
    setCoordinate(16, 2, "/areas/eledhel/south-rural-route-02/16x2.c", "path");
    setCoordinate(17, 2, "/areas/eledhel/south-rural-route-02/17x2.c", "path");
    setCoordinate(18, 2, "/areas/eledhel/south-rural-route-02/18x2.c", "path");
    setCoordinate(19, 2, "/areas/eledhel/south-rural-route-02/19x2.c", "path");
    setCoordinate(20, 2, "/areas/eledhel/south-rural-route-02/20x2.c", "path");
    setCoordinate(21, 2, "/areas/eledhel/south-rural-route-02/21x2.c", "path");
    setCoordinate(22, 2, "/areas/eledhel/south-rural-route-02/22x2.c", "path");
    setCoordinate(23, 2, "/areas/eledhel/south-rural-route-02/23x2.c", "path");
    setExitCoordinate(24, 2,
        "/areas/eledhel/south-rural-route-02/24x2.c", "east");
}

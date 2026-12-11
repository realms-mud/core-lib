//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-south-route-03", "temperate",
        1530, 370, 110, 0);
    setRegionName("Rhaedhen's southern approach");
    setRegionType("rural");
    setRegionLevel(2);
    setDimensions(25, 5);
    setEntryCoordinate(24, 2,
        "/areas/eledhel/south-rural-route-03/24x2.c", "north",
        "/areas/eledhel/south-rural-route-02/24x2.c");
    setCoordinate(23, 2, "/areas/eledhel/south-rural-route-03/23x2.c", "path");
    setCoordinate(22, 2, "/areas/eledhel/south-rural-route-03/22x2.c", "path");
    setCoordinate(21, 2, "/areas/eledhel/south-rural-route-03/21x2.c", "path");
    setCoordinate(20, 2, "/areas/eledhel/south-rural-route-03/20x2.c", "path");
    setCoordinate(19, 2, "/areas/eledhel/south-rural-route-03/19x2.c", "path");
    setCoordinate(18, 2, "/areas/eledhel/south-rural-route-03/18x2.c", "path");
    setCoordinate(17, 2, "/areas/eledhel/south-rural-route-03/17x2.c", "path");
    setCoordinate(16, 2, "/areas/eledhel/south-rural-route-03/16x2.c", "path");
    setCoordinate(15, 2, "/areas/eledhel/south-rural-route-03/15x2.c", "path");
    setCoordinate(14, 2, "/areas/eledhel/south-rural-route-03/14x2.c", "path");
    setCoordinate(13, 2, "/areas/eledhel/south-rural-route-03/13x2.c", "path");
    setCoordinate(12, 2, "/areas/eledhel/south-rural-route-03/12x2.c", "path");
    setCoordinate(11, 2, "/areas/eledhel/south-rural-route-03/11x2.c", "path");
    setCoordinate(10, 2, "/areas/eledhel/south-rural-route-03/10x2.c", "path");
    setCoordinate(9, 2, "/areas/eledhel/south-rural-route-03/9x2.c", "path");
    setCoordinate(8, 2, "/areas/eledhel/south-rural-route-03/8x2.c", "path");
    setCoordinate(7, 2, "/areas/eledhel/south-rural-route-03/7x2.c", "path");
    setCoordinate(6, 2, "/areas/eledhel/south-rural-route-03/6x2.c", "path");
    setCoordinate(5, 2, "/areas/eledhel/south-rural-route-03/5x2.c", "path");
    setCoordinate(4, 2, "/areas/eledhel/south-rural-route-03/4x2.c", "path");
    setCoordinate(3, 2, "/areas/eledhel/south-rural-route-03/3x2.c", "path");
    setCoordinate(2, 2, "/areas/eledhel/south-rural-route-03/2x2.c", "path");
    setCoordinate(1, 2, "/areas/eledhel/south-rural-route-03/1x2.c", "path");
    setExitCoordinate(0, 2,
        "/areas/eledhel/south-rural-route-03/0x2.c", "north");
}

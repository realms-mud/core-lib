//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setRegionName("Linwaeth southern approach");
    setRegionType("rural");
    setRegionLevel(5);
    setWeatherLocation("linwaeth-coast", "temperate", 1540, 460, 50, 1);
    setDimensions(25, 5);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/south-rural-route-17/0x2.c", "west",
        "/areas/eledhel/south-rural-route-16/24x2.c");
    setCoordinate(1, 2, "/areas/eledhel/south-rural-route-17/1x2.c", "path");
    setCoordinate(2, 2, "/areas/eledhel/south-rural-route-17/2x2.c", "path");
    setCoordinate(3, 2, "/areas/eledhel/south-rural-route-17/3x2.c", "path");
    setCoordinate(4, 2, "/areas/eledhel/south-rural-route-17/4x2.c", "path");
    setCoordinate(5, 2, "/areas/eledhel/south-rural-route-17/5x2.c", "path");
    setCoordinate(6, 2, "/areas/eledhel/south-rural-route-17/6x2.c", "path");
    setCoordinate(7, 2, "/areas/eledhel/south-rural-route-17/7x2.c", "path");
    setCoordinate(8, 2, "/areas/eledhel/south-rural-route-17/8x2.c", "path");
    setCoordinate(9, 2, "/areas/eledhel/south-rural-route-17/9x2.c", "path");
    setCoordinate(10, 2, "/areas/eledhel/south-rural-route-17/10x2.c", "path");
    setCoordinate(11, 2, "/areas/eledhel/south-rural-route-17/11x2.c", "path");
    setCoordinate(12, 2, "/areas/eledhel/south-rural-route-17/12x2.c", "path");
    setCoordinate(13, 2, "/areas/eledhel/south-rural-route-17/13x2.c", "path");
    setCoordinate(14, 2, "/areas/eledhel/south-rural-route-17/14x2.c", "path");
    setCoordinate(15, 2, "/areas/eledhel/south-rural-route-17/15x2.c", "path");
    setCoordinate(16, 2, "/areas/eledhel/south-rural-route-17/16x2.c", "path");
    setCoordinate(17, 2, "/areas/eledhel/south-rural-route-17/17x2.c", "path");
    setCoordinate(18, 2, "/areas/eledhel/south-rural-route-17/18x2.c", "path");
    setCoordinate(19, 2, "/areas/eledhel/south-rural-route-17/19x2.c", "path");
    setCoordinate(20, 2, "/areas/eledhel/south-rural-route-17/20x2.c", "path");
    setExitCoordinate(21, 2,
        "/areas/eledhel/south-rural-route-17/21x2.c", "south");
}

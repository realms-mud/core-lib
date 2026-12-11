//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-south-route-12", "temperate",
        1538, 420, 70, 0);
    setRegionName("Aelwen woodland approach");
    setRegionType("rural");
    setRegionLevel(4);
    setDimensions(25, 5);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/south-rural-route-12/0x2.c", "west",
        "/areas/eledhel/south-rural-route-11/24x2.c");
    setCoordinate(1, 2, "/areas/eledhel/south-rural-route-12/1x2.c", "path");
    setCoordinate(2, 2, "/areas/eledhel/south-rural-route-12/2x2.c", "path");
    setCoordinate(3, 2, "/areas/eledhel/south-rural-route-12/3x2.c", "path");
    setCoordinate(4, 2, "/areas/eledhel/south-rural-route-12/4x2.c", "path");
    setCoordinate(5, 2, "/areas/eledhel/south-rural-route-12/5x2.c", "path");
    setCoordinate(6, 2, "/areas/eledhel/south-rural-route-12/6x2.c", "path");
    setCoordinate(7, 2, "/areas/eledhel/south-rural-route-12/7x2.c", "path");
    setCoordinate(8, 2, "/areas/eledhel/south-rural-route-12/8x2.c", "path");
    setCoordinate(9, 2, "/areas/eledhel/south-rural-route-12/9x2.c", "path");
    setCoordinate(10, 2, "/areas/eledhel/south-rural-route-12/10x2.c", "path");
    setCoordinate(11, 2, "/areas/eledhel/south-rural-route-12/11x2.c", "path");
    setCoordinate(12, 2, "/areas/eledhel/south-rural-route-12/12x2.c", "path");
    setCoordinate(13, 2, "/areas/eledhel/south-rural-route-12/13x2.c", "path");
    setCoordinate(14, 2, "/areas/eledhel/south-rural-route-12/14x2.c", "path");
    setCoordinate(15, 2, "/areas/eledhel/south-rural-route-12/15x2.c", "path");
    setCoordinate(16, 2, "/areas/eledhel/south-rural-route-12/16x2.c", "path");
    setCoordinate(17, 2, "/areas/eledhel/south-rural-route-12/17x2.c", "path");
    setCoordinate(18, 2, "/areas/eledhel/south-rural-route-12/18x2.c", "path");
    setCoordinate(19, 2, "/areas/eledhel/south-rural-route-12/19x2.c", "path");
    setCoordinate(20, 2, "/areas/eledhel/south-rural-route-12/20x2.c", "path");
    setCoordinate(21, 2, "/areas/eledhel/south-rural-route-12/21x2.c", "path");
    setCoordinate(22, 2, "/areas/eledhel/south-rural-route-12/22x2.c", "path");
    setCoordinate(23, 2, "/areas/eledhel/south-rural-route-12/23x2.c", "path");
    setExitCoordinate(24, 2,
        "/areas/eledhel/south-rural-route-12/24x2.c", "east");
}

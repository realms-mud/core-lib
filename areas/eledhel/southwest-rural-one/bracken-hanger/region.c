//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("eledhel-bracken-hanger", "temperate",
        1510, 370, 330, 0);
    setRegionName("Bracken Hanger");
    setRegionType("forest");
    setRegionLevel(2);
    asManualRegion();
    setDimensions(4, 3);
    setEntryCoordinate(0, 0,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x0.c", "west",
        "/areas/eledhel/southwest-rural-one/15x1.c");

    setCoordinate(0, 0,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x0.c", "entry");
    setCoordinate(1, 0,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x0.c", "path");
    setCoordinate(2, 0,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x0.c", "path");
    setCoordinate(3, 0,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x0.c", "path");
    setCoordinate(0, 1,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x1.c", "path");
    setCoordinate(1, 1,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x1.c", "room");
    setCoordinate(2, 1,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x1.c", "room");
    setCoordinate(3, 1,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x1.c", "path");
    setCoordinate(0, 2,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/0x2.c", "path");
    setCoordinate(1, 2,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/1x2.c", "path");
    setCoordinate(2, 2,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/2x2.c", "path");
    setCoordinate(3, 2,
        "/areas/eledhel/southwest-rural-one/bracken-hanger/3x2.c", "room");
}

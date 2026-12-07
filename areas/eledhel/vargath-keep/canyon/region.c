//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("vargath-canyon", "temperate", 1425, 180, 520, 0);
    setRegionName("Vargath's canyon and ironworks");
    setRegionType("forest");
    setRegionLevel(15);
    setDimensions(5, 5);
    setSettlementChance(-1);
    setEntryCoordinate(0, 2,
        "/areas/eledhel/vargath-keep/canyon/0x2.c", "west",
        "/areas/eledhel/vargath-keep/limestone-caves/4x2.c");

    setCoordinate(0, 2, "/areas/eledhel/vargath-keep/canyon/0x2.c",
        "entry");
    setCoordinate(1, 2, "/areas/eledhel/vargath-keep/canyon/1x2.c",
        "path");
    setCoordinate(2, 2, "/areas/eledhel/vargath-keep/canyon/2x2.c",
        "path");
    setCoordinate(3, 2, "/areas/eledhel/vargath-keep/canyon/3x2.c",
        "path");
    setCoordinate(4, 2, "/areas/eledhel/vargath-keep/canyon/4x2.c",
        "exit");
    setCoordinate(1, 1, "/areas/eledhel/vargath-keep/canyon/1x1.c",
        "room");
    setCoordinate(2, 1, "/areas/eledhel/vargath-keep/canyon/2x1.c",
        "room");
    setCoordinate(3, 1, "/areas/eledhel/vargath-keep/canyon/3x1.c",
        "room");
    setCoordinate(4, 1, "/areas/eledhel/vargath-keep/canyon/4x1.c",
        "room");
    setCoordinate(1, 3, "/areas/eledhel/vargath-keep/canyon/1x3.c",
        "room");
    setCoordinate(2, 3, "/areas/eledhel/vargath-keep/canyon/2x3.c",
        "path");
    setCoordinate(3, 3, "/areas/eledhel/vargath-keep/canyon/3x3.c",
        "room");
    setCoordinate(4, 3, "/areas/eledhel/vargath-keep/canyon/4x3.c",
        "path");
    setCoordinate(0, 4, "/areas/eledhel/vargath-keep/canyon/0x4.c",
        "room");
    setCoordinate(1, 4, "/areas/eledhel/vargath-keep/canyon/1x4.c",
        "path");
    setCoordinate(2, 4, "/areas/eledhel/vargath-keep/canyon/2x4.c",
        "room");
    setCoordinate(3, 4, "/areas/eledhel/vargath-keep/canyon/3x4.c",
        "room");
    setCoordinate(4, 4, "/areas/eledhel/vargath-keep/canyon/4x4.c",
        "room");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("ethyl-tirath-camp", "temperate", 1490, 135, 130, 0);
    setRegionName("Ethyl-Tirath Aegis Encampment");
    setRegionType("rural");
    setRegionLevel(1);
    asManualRegion();
    setDimensions(10, 8);

    setEntryCoordinate(0, 4, "/areas/ethyl-tirath/camp/0x4.c",
        "east", "/areas/ethyl-tirath/approach/9x6.c");
    setCoordinate(0, 5, "/areas/ethyl-tirath/camp/0x5.c", "road");
    setCoordinate(1, 5, "/areas/ethyl-tirath/camp/1x5.c", "road");
    setCoordinate(2, 5, "/areas/ethyl-tirath/camp/2x5.c", "road");
    setCoordinate(3, 5, "/areas/ethyl-tirath/camp/3x5.c", "road");
    setCoordinate(4, 5, "/areas/ethyl-tirath/camp/4x5.c", "road");
    setCoordinate(5, 5, "/areas/ethyl-tirath/camp/5x5.c", "road");
    setCoordinate(6, 5, "/areas/ethyl-tirath/camp/6x5.c", "road");
    setCoordinate(7, 5, "/areas/ethyl-tirath/camp/7x5.c", "road");
    setCoordinate(2, 6, "/areas/ethyl-tirath/camp/2x6.c", "service");
    setCoordinate(1, 6, "/areas/ethyl-tirath/camp/1x6.c", "service");
    setCoordinate(3, 4, "/areas/ethyl-tirath/camp/3x4.c", "service");
    setCoordinate(2, 4, "/areas/ethyl-tirath/camp/2x4.c", "service");
    setCoordinate(7, 6, "/areas/ethyl-tirath/camp/7x6.c", "service");
}

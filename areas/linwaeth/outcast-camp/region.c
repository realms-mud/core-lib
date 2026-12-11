//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("linwaeth-outcast-camp", "temperate",
        1538, 455, 150, 0);
    setRegionName("The Outcast Camp");
    setRegionType("forest");
    setRegionLevel(2);
    setSettlementChance(-1);
    asManualRegion();
    setDimensions(3, 2);
    setEntryCoordinate(1, 1,
        "/areas/linwaeth/outcast-camp/1x1.c", "east",
        "/areas/linwaeth/10x8.c");

    setCoordinate(0, 0, "/areas/linwaeth/outcast-camp/0x0.c", "room");
    setCoordinate(1, 0, "/areas/linwaeth/outcast-camp/1x0.c", "room");
    setCoordinate(2, 0, "/areas/linwaeth/outcast-camp/2x0.c", "room");
    setCoordinate(0, 1, "/areas/linwaeth/outcast-camp/0x1.c", "room");
    setCoordinate(1, 1, "/areas/linwaeth/outcast-camp/1x1.c", "entry");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("willowweir", "temperate", 1470, 265, 70, 0);
    setRegionName("Willowweir Press Cellar");
    setRegionType("rural");
    setRegionLevel(2);
    asManualRegion();
    setDimensions(3, 2);

    setEntryCoordinate(1, 0,
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/12x0.c",
        "up",
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/press-yard.c");
    setCoordinate(1, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/12x1.c",
        "room");
    setCoordinate(0, 1,
        "/areas/northern-road/ethyl-corridor/willowweir-press-cellar/11x1.c",
        "room");
}

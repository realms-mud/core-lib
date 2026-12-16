//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/region.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setWeatherLocation("argalach-castle", "temperate", 1515, 325, 150, 1);
    setRegionName("Argalach Castle Grounds");
    setRegionType("rural");
    setRegionLevel(3);
    asManualRegion();
    setDimensions(3, 3);

    setEntryCoordinate(0, 2,
        "/areas/argalach-castle/grounds/0x2.c", "west",
        "/lib/modules/domains/trading/ports/argalach-castle.c");
    setCoordinate(1, 2,
        "/areas/argalach-castle/grounds/1x2.c", "wall");
    setCoordinate(2, 2,
        "/areas/argalach-castle/grounds/2x2.c", "tower");
    setCoordinate(1, 1,
        "/areas/argalach-castle/grounds/1x1.c", "courtyard");
    setCoordinate(2, 1,
        "/areas/argalach-castle/grounds/2x1.c", "courtyard");
    setCoordinate(1, 0,
        "/areas/argalach-castle/grounds/1x0.c", "courtyard");
    setCoordinate(2, 0,
        "/areas/argalach-castle/grounds/2x0.c", "keep");
    addCampaignBreachableEdge(([
        "segment": "2x0",
        "direction": "north",
        "destination": "2x1"
    ]));
}

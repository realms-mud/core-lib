//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");

    setShortDescription("A quiet lane of old stone houses on Records Row");
    addFeature("/lib/environment/features/paths/cobblestone-road.c",
        "south");
    addDecorator("north-south road");
    addObject("/areas/eledhel/central-city/characters/widow-tessaly.c");

    addExit("south", "/areas/eledhel/central-city/8x4.c");
}

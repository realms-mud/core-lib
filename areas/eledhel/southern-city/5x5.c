//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addDecorator("building horizontal north");
    addBuilding(
        "/areas/eledhel/southern-city/copyists-row/paper-shop.c",
        "north",
        "/areas/eledhel/southern-city/copyists-row/2x0.c");

    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");

    addExit("east", "/areas/eledhel/southern-city/6x5.c");
    addExit("west", "/areas/eledhel/southern-city/4x5.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addObject("/areas/eledhel/southern-city/characters/streets/"
        "jalen.c");
    setTerrain("/lib/environment/terrain/city.c");
    addDecorator("building horizontal north");
    addBuilding(
        "/areas/eledhel/southern-city/copyists-row/copyist-shop.c",
        "north",
        "/areas/eledhel/southern-city/copyists-row/0x0.c");

    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");

    addExit("east", "/areas/eledhel/southern-city/3x5.c");
    addExit("west", "/areas/eledhel/southern-city/1x5.c");
}

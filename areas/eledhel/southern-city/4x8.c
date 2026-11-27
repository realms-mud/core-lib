//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addObject("/areas/eledhel/southern-city/characters/streets/"
        "rethen.c");
    setTerrain("/lib/environment/terrain/city.c");
    addDecorator("building horizontal south");
    addBuilding(
        "/areas/eledhel/southern-city/copyists-row/copyist-shop.c",
        "south",
        "/areas/eledhel/southern-city/copyists-row/2x1.c");

    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");

    addExit("east", "/areas/eledhel/southern-city/5x8.c");
    addExit("west", "/areas/eledhel/southern-city/3x8.c");
}

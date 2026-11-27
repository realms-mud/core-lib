//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addDecorator("building horizontal south");
    addBuilding(
        "/areas/eledhel/southern-city/copyists-row/copyist-shop.c",
        "south",
        "/areas/eledhel/southern-city/copyists-row/3x1.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");

    addExit("east", "/areas/eledhel/southern-city/6x8.c");
    addExit("west", "/areas/eledhel/southern-city/4x8.c");
}

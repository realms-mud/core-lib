//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addObject("/areas/eledhel/southern-city/characters/streets/"
        "kaelin.c");
    setTerrain("/lib/environment/terrain/city.c");
    addDecorator("building horizontal south");
    addBuilding(
        "/areas/eledhel/southern-city/copyists-row/paper-shop.c",
        "south",
        "/areas/eledhel/southern-city/copyists-row/0x1.c");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");

    addExit("east", "/areas/eledhel/southern-city/3x8.c");
    addExit("west", "/areas/eledhel/southern-city/1x8.c");
}

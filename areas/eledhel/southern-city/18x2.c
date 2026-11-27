//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addObject("/areas/eledhel/southern-city/characters/streets/"
        "irielle.c");
    setTerrain("/lib/environment/terrain/city.c");
    addItem("/areas/eledhel/southern-city/items/"
        "lamplighter-ladder.c", "east");
    addBuilding("/lib/environment/buildings/shops/inn.c", "north");
    addBuilding("/lib/environment/buildings/military/"
        "military-training-ground.c", "south");
    addBuilding("/lib/environment/buildings/military/city-wall.c", "south");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");

    addExit("west", "/areas/eledhel/southern-city/17x2.c");
    addExit("east", "/areas/eledhel/southern-city/19x2.c");
    addExit("up",
        "/areas/eledhel/southern-city/lantern-row-roofs/0x0.c");
}

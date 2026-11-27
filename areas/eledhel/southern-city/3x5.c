//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD, All rights reserved. See
//                      the accompanying LICENSE file for details.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addObject("/areas/eledhel/southern-city/characters/streets/"
        "miral.c");
    setTerrain("/lib/environment/terrain/city.c");
    addDecorator("building horizontal north");
    addBuilding(
        "/areas/eledhel/southern-city/physic-garden/garden-gate.c",
        "north",
        "/areas/eledhel/southern-city/physic-garden/0x0.c");

    addFeature("/lib/environment/features/paths/cobblestone-road.c", "east");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "west");

    addExit("east", "/areas/eledhel/southern-city/4x5.c");
    addExit("west", "/areas/eledhel/southern-city/2x5.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/ash-stand.c", "north");
    addFeature("/lib/environment/features/water/spring.c", "south");
    addItem("/lib/environment/items/objects/spring-votive-stones.c",
        "south");
    addNonCombatCreature(({ "priest" }));
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-01/11x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-01/13x2.c");
}

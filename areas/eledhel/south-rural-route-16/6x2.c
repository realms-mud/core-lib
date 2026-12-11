//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/ash-stand.c", "north");
    addFeature("/lib/environment/features/water/spring.c", "south");
    addItem("/lib/environment/items/objects/spring-votive-stones.c",
        "south");
    setEncounterLevel(2);
    addRandomCreature(({ "chipmunk", "raven" }));
    addExit("west", "/areas/eledhel/south-rural-route-16/5x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-16/7x2.c");
}

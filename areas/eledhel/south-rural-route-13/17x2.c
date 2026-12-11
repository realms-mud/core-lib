//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/water/pond.c", "south");
    addFeature("/lib/environment/features/trees/willow-stand.c", "north");
    setEncounterLevel(2);
    addRandomCreature(({ "beaver" }));
    addExit("west", "/areas/eledhel/south-rural-route-13/16x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-13/18x2.c");
}

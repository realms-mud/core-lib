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
    addFeature("/lib/environment/features/water/creek.c", "south");
    addFeature("/lib/environment/features/trees/willow-stand.c", "north");
    setEncounterLevel(4);
    addRandomCreature(({ "otter", "raccoon" }));
    addExit("west", "/areas/eledhel/south-rural-route-08/11x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-08/13x2.c");
}

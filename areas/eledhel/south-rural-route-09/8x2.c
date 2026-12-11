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
    addFeature("/lib/environment/features/trees/ash-stand.c", "south");
    addRandomCreature(({ "red fox", "white-tail deer" }));
    addExit("west", "/areas/eledhel/south-rural-route-09/7x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-09/9x2.c");
}

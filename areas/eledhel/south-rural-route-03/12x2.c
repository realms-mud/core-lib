//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/trees/hazel-stand.c", "north");
    addFeature("/lib/environment/features/trees/elder-stand.c", "south");
    addNonCombatCreature(({ "forester" }));
    addExit("east", "/areas/eledhel/south-rural-route-03/13x2.c");
    addExit("west", "/areas/eledhel/south-rural-route-03/11x2.c");
}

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
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addRandomCreature(({ "white-tail deer", "red fox" }));
    addExit("west", "/areas/eledhel/south-rural-route-10/18x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-10/20x2.c");
}

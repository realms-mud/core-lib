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
    addFeature("/lib/environment/features/trees/elm-stand.c", "north");
    addFeature("/lib/environment/features/trees/hazel-stand.c", "south");
    setEncounterLevel(3);
    addRandomCreature(({ "gray squirrel", "red fox" }));
    addExit("west", "/areas/eledhel/south-rural-route-16/17x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-16/19x2.c");
}

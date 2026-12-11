//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("farm track east-west");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/alder-stand.c", "south");
    addRandomCreature(({ "red fox" }));
    addExit("west", "/areas/eledhel/south-rural-route-11/6x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-11/8x2.c");
}

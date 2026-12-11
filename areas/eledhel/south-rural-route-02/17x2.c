//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/paper-birch-stand.c",
        "south");
    addFeature("/lib/environment/features/trees/hazel-stand.c",
        "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-02/16x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-02/18x2.c");
}

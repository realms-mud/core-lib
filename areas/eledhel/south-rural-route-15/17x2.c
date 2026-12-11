//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature(
        "/lib/environment/features/water/river-with-bridge.c", "north");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addRandomCreature(({ "otter", "raccoon" }));
    addExit("west", "/areas/eledhel/south-rural-route-15/16x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-15/18x2.c");
}

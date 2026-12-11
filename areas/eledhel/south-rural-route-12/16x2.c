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
    addFeature("/lib/environment/features/water/river-with-bridge.c",
        "south");
    addFeature("/lib/environment/features/water/stream.c", "south");
    addItem("/areas/eledhel/south-rural-route-12/mill-tally.c", "north");
    addExit("west", "/areas/eledhel/south-rural-route-12/15x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-12/17x2.c");
}

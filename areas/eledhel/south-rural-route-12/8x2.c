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
        "north");
    addFeature("/lib/environment/features/water/brook.c", "north");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "south");
    addExit("west", "/areas/eledhel/south-rural-route-12/7x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-12/9x2.c");
}

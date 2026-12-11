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
    addFeature("/lib/environment/features/water/stream.c", "south");
    addItem("/lib/environment/items/crafts/mill-wheel.c", "south");
    addItem("/lib/environment/items/crafts/mill-gears.c", "east");
    addObject("/areas/eledhel/south-rural-route-12/characters/adereth.c");
    addExit("west", "/areas/eledhel/south-rural-route-12/14x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-12/16x2.c");
}

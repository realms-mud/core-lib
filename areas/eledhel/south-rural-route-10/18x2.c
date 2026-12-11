//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/water/river-with-bridge.c",
        "south");
    addItem("/lib/environment/items/objects/broken-cart.c", "north");
    addObject("/areas/eledhel/south-rural-route-10/characters/naethwen.c");
    addExit("west", "/areas/eledhel/south-rural-route-10/17x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-10/19x2.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("village road T-south");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addFeature("/lib/environment/features/water/river.c", "southwest");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    addObject("/areas/eledhel/south-rural-route-07/characters/"
        "lethren/lethren.c");
    addExit("west", "/areas/eledhel/south-rural-route-07/21x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-07/23x2.c");
    addExit("south", "/areas/eledhel/dhorlen/3x1.c");
}

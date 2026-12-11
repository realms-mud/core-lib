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
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/water/ravine-creek.c", "south");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addItem("/lib/environment/items/objects/hitching-post.c", "west");
    addItem("/lib/environment/items/objects/water-trough.c", "east");
    addNonCombatCreature(({ "city guard" }));
    addExit("west", "/areas/eledhel/south-rural-route-08/17x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-08/19x2.c");
    addExit("south", "/areas/eledhel/hadrath/watchlands/0x0.c");
}

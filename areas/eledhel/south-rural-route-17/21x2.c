//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/village.c");
    addDecorator("farm path south-west bend");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addItem("/lib/environment/items/objects/water-trough.c", "north");
    addItem("/lib/environment/items/objects/wooden-fence.c", "east");
    addObject("/areas/eledhel/south-rural-route-17/characters/oren.c");
    addExit("west", "/areas/eledhel/south-rural-route-17/20x2.c");
    addExit("south", "/areas/linwaeth/12x0.c");
}

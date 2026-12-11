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
    addFeature("/lib/environment/features/water/river.c", "south");
    addItem("/lib/environment/items/objects/water-trough.c", "north");
    addExit("west", "/areas/eledhel/south-rural-route-07/7x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-07/9x2.c");
}

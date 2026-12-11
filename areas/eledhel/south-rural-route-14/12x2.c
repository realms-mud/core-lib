//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/water/creek.c", "south");
    addItem("/lib/environment/items/objects/rope-bundle.c", "north");
    addExit("west", "/areas/eledhel/south-rural-route-14/11x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/13x2.c");
}

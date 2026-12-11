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
    addFeature("/lib/environment/features/water/pond.c", "north");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "south");
    addItem("/lib/environment/items/objects/sack-pile.c", "east");
    addExit("west", "/areas/eledhel/south-rural-route-14/9x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/11x2.c");
}

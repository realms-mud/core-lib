//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/landforms/tor.c", "south");
    addItem("/lib/environment/items/objects/stone-pile.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-01/17x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-01/19x2.c");
}

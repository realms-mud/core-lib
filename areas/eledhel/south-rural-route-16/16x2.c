//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addFeature("/lib/environment/features/landforms/knoll.c", "south");
    addExit("west", "/areas/eledhel/south-rural-route-16/15x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-16/17x2.c");
}

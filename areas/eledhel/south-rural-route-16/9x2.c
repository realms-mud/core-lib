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
    addFeature("/lib/environment/features/landforms/knoll.c", "south");
    addItem("/lib/environment/items/objects/milestone.c", "north");
    addExit("west", "/areas/eledhel/south-rural-route-16/8x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-16/10x2.c");
}

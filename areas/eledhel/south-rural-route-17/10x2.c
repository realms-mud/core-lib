//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("farm track east-west");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "south");
    addExit("west", "/areas/eledhel/south-rural-route-17/9x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-17/11x2.c");
}

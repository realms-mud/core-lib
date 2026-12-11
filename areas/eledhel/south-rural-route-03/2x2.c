//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/landforms/crag.c", "south");
    addItem("/lib/environment/items/objects/stone-pile.c", "north");
    addExit("east", "/areas/eledhel/south-rural-route-03/3x2.c");
    addExit("west", "/areas/eledhel/south-rural-route-03/1x2.c");
}

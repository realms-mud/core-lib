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
    addFeature("/lib/environment/features/landforms/hollow.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addExit("west", "/areas/eledhel/south-rural-route-16/14x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-16/16x2.c");
}

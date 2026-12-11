//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/beech-stand.c", "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addObject("/areas/eledhel/south-rural-route-12/characters/belven.c");
    addExit("west", "/areas/eledhel/south-rural-route-12/10x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-12/12x2.c");
}

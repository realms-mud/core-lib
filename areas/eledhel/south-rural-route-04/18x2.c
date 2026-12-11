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
    addFeature("/lib/environment/features/trees/birch-stand.c", "north");
    addItem("/lib/environment/items/objects/woodpile.c", "south");
    addRandomCreature(({ "red squirrel" }));
    addExit("west", "/areas/eledhel/south-rural-route-04/17x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-04/19x2.c");
}

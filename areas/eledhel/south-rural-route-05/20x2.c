//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village road T-north");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addFeature("/lib/environment/features/trees/apple-stand.c", "south");
    addItem("/lib/environment/items/objects/signPost.c", "north");

    addExit("west", "/areas/eledhel/south-rural-route-05/19x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-05/21x2.c");
    addExit("north", "/areas/eledhel/tirwen/3x1.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("village road corner SW");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addFeature("/lib/environment/features/trees/ash-stand.c", "north");
    addItem("/lib/environment/items/objects/boundary-stone.c", "east");
    addExit("west", "/areas/eledhel/south-rural-route-07/23x2.c");
    addExit("south", "/areas/eledhel/southwest-rural-four/12x0.c");
}

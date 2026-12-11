//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("village road corner NW");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addFeature("/lib/environment/features/trees/beech-stand.c", "south");
    addItem("/lib/environment/items/objects/milestone.c", "east");
    addExit("west", "/areas/eledhel/south-rural-route-03/23x2.c");
    addExit("north", "/areas/eledhel/south-rural-route-02/24x2.c");
}

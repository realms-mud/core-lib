//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "south");
    addExit("west", "/areas/eledhel/south-rural-route-13/20x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-13/22x2.c");
}

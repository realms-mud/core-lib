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
    addFeature("/lib/environment/features/trees/oak-stand.c", "north");
    addItem("/lib/environment/items/objects/feeding-trough.c", "south");
    addExit("west", "/areas/eledhel/south-rural-route-08/20x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-08/22x2.c");
}

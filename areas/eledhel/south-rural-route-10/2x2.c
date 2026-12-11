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
    addItem("/lib/environment/items/objects/feeding-trough.c", "south");
    addObject("/areas/eledhel/south-rural-route-10/characters/gwilwen.c");
    addExit("west", "/areas/eledhel/south-rural-route-10/1x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-10/3x2.c");
}

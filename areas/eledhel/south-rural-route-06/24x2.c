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
    addFeature("/lib/environment/features/water/shallow-ford.c", "south");
    addFeature("/lib/environment/features/trees/alder-stand.c", "north");

    addExit("west", "/areas/eledhel/south-rural-route-06/23x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-07/0x2.c");
}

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
    addFeature("/lib/environment/features/landforms/valley.c", "south");
    addFeature("/lib/environment/features/water/river.c", "north");

    addExit("west", "/areas/eledhel/south-rural-route-06/10x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-06/12x2.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-01/1x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-01/3x2.c");
}

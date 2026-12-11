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
    addFeature("/lib/environment/features/landforms/dale.c", "south");
    addFeature("/lib/environment/features/plants/raspberry-canes.c", "north");
    addRandomCreature(({ "red fox" }));
    addExit("west", "/areas/eledhel/south-rural-route-04/4x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-04/6x2.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/landforms/dale.c", "north");
    addFeature("/lib/environment/features/plants/raspberry-canes.c", "south");
    addExit("east", "/areas/eledhel/south-rural-route-03/18x2.c");
    addExit("west", "/areas/eledhel/south-rural-route-03/16x2.c");
}

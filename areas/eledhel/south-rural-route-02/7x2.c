//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-02/6x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-02/8x2.c");
}

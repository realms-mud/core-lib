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
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addFeature("/lib/environment/features/landforms/ridge.c", "south");
    addRandomCreature(({ "red fox", "white-tail deer" }));
    addExit("west", "/areas/eledhel/south-rural-route-15/1x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-15/3x2.c");
}

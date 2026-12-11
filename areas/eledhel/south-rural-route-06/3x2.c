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
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addItem("/lib/environment/items/objects/milestone.c", "south");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "north");

    addExit("west", "/areas/eledhel/south-rural-route-06/2x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-06/4x2.c");
}

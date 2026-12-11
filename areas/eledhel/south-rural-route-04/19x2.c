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
    addFeature("/lib/environment/features/landforms/hummock.c", "south");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "north");
    addRandomCreature(({ "white-tail deer" }));
    addExit("west", "/areas/eledhel/south-rural-route-04/18x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-04/20x2.c");
}

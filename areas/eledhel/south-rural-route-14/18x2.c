//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/plants/raspberry-canes.c", "north");
    addFeature("/lib/environment/features/landforms/hummock.c", "south");
    addItem("/lib/environment/items/objects/hand-cart.c", "east");
    addExit("west", "/areas/eledhel/south-rural-route-14/17x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/19x2.c");
}

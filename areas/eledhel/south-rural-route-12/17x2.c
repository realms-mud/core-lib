//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/landforms/hill.c", "north");
    addItem("/lib/environment/items/objects/hay-bale.c", "south");
    addExit("west", "/areas/eledhel/south-rural-route-12/16x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-12/18x2.c");
}

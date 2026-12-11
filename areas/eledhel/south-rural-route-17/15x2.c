//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addDecorator("farm track east-west");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/serviceberry-stand.c",
        "north");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "south");
    addExit("west", "/areas/eledhel/south-rural-route-17/14x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-17/16x2.c");
}

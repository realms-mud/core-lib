//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "north");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-01/12x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-01/14x2.c");
}

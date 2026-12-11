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
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addFeature("/lib/environment/features/plants/common-root-beds.c",
        "north");

    addExit("west", "/areas/eledhel/south-rural-route-05/3x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-05/5x2.c");
}

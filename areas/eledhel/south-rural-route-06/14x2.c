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
    addFeature("/lib/environment/features/plants/common-grain-strips.c",
        "north");
    addFeature("/lib/environment/features/trees/elder-stand.c", "south");
    addRandomCreature(({ "white-tail deer", "coyote" }));

    addExit("west", "/areas/eledhel/south-rural-route-06/13x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-06/15x2.c");
}

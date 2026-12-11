//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/birch-stand.c", "north");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "south");
    addNonCombatCreature(({ "forester" }));
    addRandomCreature(({ "coyote" }));
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-02/13x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-02/15x2.c");
}

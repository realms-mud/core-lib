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
    addFeature("/lib/environment/features/plants/common-root-beds.c",
        "north");
    addFeature("/lib/environment/features/plants/common-pulse-rows.c",
        "south");
    addNonCombatCreature(({ "farmer" }));
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-02/7x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-02/9x2.c");
}

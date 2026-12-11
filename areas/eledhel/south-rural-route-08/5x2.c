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
    addFeature("/lib/environment/features/water/creek.c", "south");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addFeature("/lib/environment/features/plants/common-pulse-rows.c",
        "east");
    addNonCombatCreature(({ "farmer" }));
    addExit("west", "/areas/eledhel/south-rural-route-08/4x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-08/6x2.c");
}

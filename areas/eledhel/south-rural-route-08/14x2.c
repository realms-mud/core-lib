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
    addFeature("/lib/environment/features/water/river-with-bridge.c");
    addFeature("/lib/environment/features/plants/common-pulse-rows.c",
        "south");
    addItem("/lib/environment/items/objects/broken-cart.c", "north");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "east");
    addNonCombatCreature(({ "city guard" }));
    addExit("west", "/areas/eledhel/south-rural-route-08/13x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-08/15x2.c");
}

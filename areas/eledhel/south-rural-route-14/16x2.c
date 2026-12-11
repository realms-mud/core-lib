//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/hollow.c", "south");
    addItem("/lib/environment/items/marine/fishing-shack.c", "north");
    addItem("/lib/environment/items/marine/fishing-net.c", "east");
    addItem("/lib/environment/items/marine/crate-of-fish.c", "west");
    addNonCombatCreature(({ "fisher" }));
    addExit("west", "/areas/eledhel/south-rural-route-14/15x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/17x2.c");
}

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
    addItem("/lib/environment/items/objects/wheelbarrow.c", "south");
    addNonCombatCreature(({ "farmer" }));
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-01/8x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-01/10x2.c");
}

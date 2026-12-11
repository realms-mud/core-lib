//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/water/brook.c", "south");
    addFeature("/lib/environment/features/trees/willow-stand.c", "north");
    addItem("/lib/environment/items/objects/stone-pile.c", "south");
    addNonCombatCreature(({ "farmer" }));
    addExit("east", "/areas/eledhel/south-rural-route-03/21x2.c");
    addExit("west", "/areas/eledhel/south-rural-route-03/19x2.c");
}

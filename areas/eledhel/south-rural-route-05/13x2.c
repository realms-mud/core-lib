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
    addFeature("/lib/environment/features/trees/pear-stand.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "south");
    addNonCombatCreature(({ "farmer" }));

    addExit("west", "/areas/eledhel/south-rural-route-05/12x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-05/14x2.c");
}

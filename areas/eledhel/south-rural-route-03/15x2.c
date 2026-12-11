//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addItem("/lib/environment/items/objects/notice-board.c", "west");
    addNonCombatCreature(({ "farmer" }));
    addExit("east", "/areas/eledhel/south-rural-route-03/16x2.c");
    addExit("west", "/areas/eledhel/south-rural-route-03/14x2.c");
}

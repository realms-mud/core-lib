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
    addFeature("/lib/environment/features/landforms/knoll.c", "south");
    addItem("/lib/environment/items/objects/milestone.c", "north");
    addNonCombatCreature(({ "farmer" }));
    addExit("east", "/areas/eledhel/south-rural-route-03/10x2.c");
    addExit("west", "/areas/eledhel/south-rural-route-03/8x2.c");
}

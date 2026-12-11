//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/landforms/valley.c", "south");
    addFeature("/lib/environment/features/water/ravine-brook.c", "north");
    addNonCombatCreature(({ "white-tail deer" }));
    addDecorator("village east-west road");
    addExit("west", "/areas/eledhel/south-rural-route-01/20x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-01/22x2.c");
}

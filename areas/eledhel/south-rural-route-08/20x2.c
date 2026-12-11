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
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    addNonCombatCreature(({ "city guard" }));
    setEncounterLevel(4);
    addRandomCreature(({ "white-tail deer", "coyote" }));
    addExit("west", "/areas/eledhel/south-rural-route-08/19x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-08/21x2.c");
}

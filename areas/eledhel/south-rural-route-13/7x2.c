//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "south");
    addItem("/lib/environment/items/objects/rope-bundle.c", "north");
    setEncounterLevel(2);
    addRandomCreature(({ "mink" }));
    addExit("west", "/areas/eledhel/south-rural-route-13/6x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-13/8x2.c");
}

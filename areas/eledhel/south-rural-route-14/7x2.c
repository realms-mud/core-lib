//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "north");
    addFeature("/lib/environment/features/trees/alder-stand.c", "south");
    addItem("/lib/environment/items/objects/notice-board.c", "east");
    setEncounterLevel(2);
    addRandomCreature(({ "beaver" }));
    addExit("west", "/areas/eledhel/south-rural-route-14/6x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/8x2.c");
}

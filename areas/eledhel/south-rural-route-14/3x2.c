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
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "south");
    addItem("/lib/environment/items/objects/feeding-trough.c", "north");
    setEncounterLevel(2);
    addRandomCreature(({ "raccoon" }));
    addExit("west", "/areas/eledhel/south-rural-route-14/2x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/4x2.c");
}

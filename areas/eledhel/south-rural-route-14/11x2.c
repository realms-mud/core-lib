//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "north");
    setEncounterLevel(2);
    addRandomCreature(({ "raccoon" }));
    addExit("west", "/areas/eledhel/south-rural-route-14/10x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/12x2.c");
}

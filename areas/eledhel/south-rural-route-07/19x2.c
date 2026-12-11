//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addFeature("/lib/environment/features/trees/alder-stand.c", "north");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "south");
    setEncounterLevel(3);
    addRandomCreature(({ "red fox", "raccoon" }));
    addExit("west", "/areas/eledhel/south-rural-route-07/18x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-07/20x2.c");
}

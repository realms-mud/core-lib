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
    addFeature("/lib/environment/features/water/pond.c", "south");
    addItem("/lib/environment/items/objects/boundary-stone.c", "north");
    setEncounterLevel(2);
    addRandomCreature(({ "muskrat" }));
    addExit("west", "/areas/eledhel/south-rural-route-14/1x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/3x2.c");
}

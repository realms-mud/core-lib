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
    addFeature("/lib/environment/features/water/stream.c", "south");
    addItem("/lib/environment/items/objects/rope-bundle.c", "north");
    setEncounterLevel(2);
    addRandomCreature(({ "otter" }));
    addExit("west", "/areas/eledhel/south-rural-route-14/4x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-14/6x2.c");
}

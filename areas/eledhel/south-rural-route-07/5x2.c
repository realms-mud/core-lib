//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("village east-west road");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/alder-stand.c", "south");
    addFeature("/lib/environment/features/water/creek.c", "north");
    setEncounterLevel(3);
    addRandomCreature(({ "otter", "muskrat" }));
    addExit("west", "/areas/eledhel/south-rural-route-07/4x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-07/6x2.c");
}

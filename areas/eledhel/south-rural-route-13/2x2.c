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
    addFeature("/lib/environment/features/trees/alder-stand.c", "west");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "east");
    setEncounterLevel(2);
    addRandomCreature(({ "red squirrel" }));
    addExit("west", "/areas/eledhel/south-rural-route-13/1x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-13/3x2.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addDecorator("farm track east-west");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/water/field-drain.c", "north");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c",
        "south");
    setEncounterLevel(5);
    addRandomCreature(({ "muskrat", "raccoon" }));
    addExit("west", "/areas/eledhel/south-rural-route-17/5x2.c");
    addExit("east", "/areas/eledhel/south-rural-route-17/7x2.c");
}

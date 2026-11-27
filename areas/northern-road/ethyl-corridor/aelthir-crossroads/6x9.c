//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/water/brook.c", "west");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addDecorator("village garden");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/6x8.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/5x9.c");

    setEncounterLevel(3);
    addRandomCreature(({ "white-tail deer" }));
}

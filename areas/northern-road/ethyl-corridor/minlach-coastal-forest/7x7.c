//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/clearing.c");
    addFeature("/lib/environment/features/trees/pine-stand.c", "east");
    addDecorator("farm path south dead end");
    setEncounterLevel(2);
    addRandomCreature(({ "white-tail deer", "red fox" }));
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/7x8.c");
}

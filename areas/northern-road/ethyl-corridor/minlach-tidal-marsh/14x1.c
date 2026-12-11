//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/trees/alder-stand.c", "south");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village east-west road");
    setEncounterLevel(2);
    addRandomCreature(({ "mink", "red fox" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/15x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/13x1.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addFeature("/lib/environment/features/water/creek.c", "south");
    addDecorator("forest trail east-west");
    setEncounterLevel(2);
    addRandomCreature(({ "red fox", "white-tail deer" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/15x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/13x1.c");
}

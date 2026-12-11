//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A bramble hedge shelters the upper field");
    addFeature("/lib/environment/features/plants/blackberry-bramble.c", "north");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village east-west road");
    setEncounterLevel(2);
    addRandomCreature(({ "weasel", "red fox" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x1.c");
}

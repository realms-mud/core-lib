//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The sheep-wash drain empties toward the creek");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village east-west road");
    setEncounterLevel(2);
    addRandomCreature(({ "otter", "mink" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x7.c");
}

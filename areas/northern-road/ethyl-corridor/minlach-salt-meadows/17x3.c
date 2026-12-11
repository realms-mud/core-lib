//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A broken cart hoop lies beside the road");
    addFeature("/lib/environment/features/paths/road.c");
    addItem("/lib/environment/items/objects/broken-cart.c", "north");
    addDecorator("village east-west road");
    setEncounterLevel(2);
    addRandomCreature(({ "raven", "red fox" }));
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/16x3.c");
}

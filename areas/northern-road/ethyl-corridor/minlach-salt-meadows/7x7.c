//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A shallow pool beside the old net line");
    addFeature("/lib/environment/features/water/tidal-pool.c", "west");
    addFeature("/lib/environment/features/plants/common-root-beds.c",
        "south");
    addObject("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/lissa-penn.c");
    addDecorator("farm path south dead end");
    setEncounterLevel(2);
    addRandomCreature(({ "muskrat", "red fox" }));
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/7x8.c");
}

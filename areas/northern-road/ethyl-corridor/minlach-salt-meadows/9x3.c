//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The creek bends around an eel-fishing stake");
    addFeature("/lib/environment/features/water/tidal-pool.c");
    addItem("/lib/environment/items/marine/fishing-net.c", "south");
    addDecorator("farm path west dead end");
    setEncounterLevel(2);
    addRandomCreature(({ "otter", "muskrat" }));
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x3.c");
}

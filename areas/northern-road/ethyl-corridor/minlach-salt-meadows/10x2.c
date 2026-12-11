//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A peat ridge hides the ruined pan yard");
    addItem("/lib/environment/items/objects/signPost.c", "east");
    addFeature("/lib/environment/features/water/pond.c", "north");
    addObject("/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "characters/mab-greer.c");
    addDecorator("village north-south road");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x1.c");
}

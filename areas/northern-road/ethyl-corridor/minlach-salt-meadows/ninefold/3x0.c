//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ruin-exterior.c");
    setShortDescription("A collapsed pan wall leads around the north end");
    addFeature("/lib/environment/features/landforms/ridge.c");
    addDecorator("farm path south-west bend");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/2x0.c");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/3x1.c");
}

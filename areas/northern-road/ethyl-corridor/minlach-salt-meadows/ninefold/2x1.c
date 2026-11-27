//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ruin-exterior.c");
    setShortDescription("A peat cellar has sunk below the pan floor");
    addFeature("/lib/environment/features/vegetation/peat-bog.c");
    addDecorator("farm track T-north");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/2x0.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/1x1.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/3x1.c");
}

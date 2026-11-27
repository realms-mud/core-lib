//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ruin-exterior.c");
    setShortDescription("The Ninefold's sunken entrance pan");
    addFeature("/lib/environment/features/landforms/ridge.c");
    addDecorator("farm path south-east bend");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/10x0.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/"
        "ninefold/1x0.c");
}

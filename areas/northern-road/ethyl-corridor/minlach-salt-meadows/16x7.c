//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A kitchen plot grows beside the salt works");
    addFeature("/lib/environment/features/plants/common-kitchen-garden.c", "north");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x7.c");
}

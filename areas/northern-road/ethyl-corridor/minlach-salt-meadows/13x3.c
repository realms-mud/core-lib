//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The peat track meets the salt-house road");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "north");
    addFeature("/lib/environment/features/paths/dirt-road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/14x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x3.c");
}

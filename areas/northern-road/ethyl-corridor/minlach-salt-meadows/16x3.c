//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A peat cut borders the raised cart road");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "south");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x3.c");
}

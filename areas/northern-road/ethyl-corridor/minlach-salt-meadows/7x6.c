//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The sheep track bends around a tidal pool");
    addFeature("/lib/environment/features/paths/path.c");
    addFeature("/lib/environment/features/water/pond.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x6.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/6x6.c");
}

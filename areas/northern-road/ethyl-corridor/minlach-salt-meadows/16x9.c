//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A field drain carries rain away from the drove");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x9.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Alder trees mark the northern creek bank");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addFeature("/lib/environment/features/trees/alder-stand.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x0.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/16x0.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A milestone faces back toward Minlach");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addItem("/lib/environment/items/objects/milestone.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/14x0.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x0.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Fresh hoofprints cross the Minlach approach");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addItem("/lib/environment/items/objects/muddy-hoofprints.c", "north");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/14x9.c");
}

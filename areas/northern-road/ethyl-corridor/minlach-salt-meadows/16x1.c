//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A signpost points toward the brine works");
    addItem("/lib/environment/items/objects/signPost.c", "north");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x1.c");
}

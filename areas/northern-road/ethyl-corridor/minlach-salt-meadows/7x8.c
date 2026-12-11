//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The dike path passes the weathered notice board");
    addItem("/lib/environment/items/objects/notice-board.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/8x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/7x7.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/landforms/knoll.c", "north");
    addFeature("/lib/environment/features/paths/path.c");
    addItem("/lib/environment/items/furniture/bench.c", "west");
    addDecorator("village road T-north");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x7.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/11x8.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Halidhen's northbound cart road");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addItem("/lib/environment/items/objects/signPost.c", "east");
    addDecorator("village road T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/11x3.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A sign warns carts away from the soft dike");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addItem("/lib/environment/items/objects/signPost.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/16x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/14x7.c");
}

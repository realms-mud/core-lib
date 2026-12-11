//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("Seashells line the creek's high-water edge");
    addFeature("/lib/environment/features/paths/road.c");
    addItem("/lib/environment/items/marine/seashells.c", "north");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/17x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/15x5.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A salt cart waits with a repaired wheel");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addItem("/lib/environment/items/objects/wagon.c", "south");
    addDecorator("village east-west road");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/16x1.c");
}

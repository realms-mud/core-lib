//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/city.c");
    addDecorator("village north-south road");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "north");
    addFeature("/lib/environment/features/paths/cobblestone-road.c", "south");
    addItem("/lib/environment/items/marine/harbor-lantern.c", "west");
    addItem("/lib/environment/items/objects/boundary-stone.c", "east");

    addExit("south", "/areas/minlach/1x4.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x9.c");
}

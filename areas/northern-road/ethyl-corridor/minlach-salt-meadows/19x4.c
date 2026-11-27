//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addItem("/lib/environment/items/objects/wooden-fence.c", "east");
    addDecorator("village road corner NW");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x4.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x3.c");
}

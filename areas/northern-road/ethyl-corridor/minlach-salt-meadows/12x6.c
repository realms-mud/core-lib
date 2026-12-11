//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A fenced grazing lane crosses the drove");
    addFeature("/lib/environment/features/paths/road.c");
    addItem("/lib/environment/items/objects/wooden-fence.c", "east");
    addDecorator("village north-south road");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x5.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x7.c");
}

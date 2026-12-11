//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("A fence conceals the Gull Cellar sluice path");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addItem("/lib/environment/items/objects/wooden-fence.c", "east");
    addExit("east", "/areas/northern-road/ethyl-corridor/"
        "minlach-salt-meadows/gull-cellar/0x0.c");
    addDecorator("farm track T-north");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x4.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x3.c");
}

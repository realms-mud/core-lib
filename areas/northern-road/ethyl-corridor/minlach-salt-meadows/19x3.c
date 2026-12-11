//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The road reaches the sea-dike turn");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addItem("/lib/environment/items/objects/wooden-fence.c", "south");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/19x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/18x3.c");
}

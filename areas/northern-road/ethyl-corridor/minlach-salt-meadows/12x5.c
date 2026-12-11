//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    setShortDescription("The road passes a pair of tide markers");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addItem("/lib/environment/items/marine/tide-marker.c", "north");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/12x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/13x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-salt-meadows/11x5.c");
}

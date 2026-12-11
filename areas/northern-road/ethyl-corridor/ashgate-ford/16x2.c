//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addItem("/lib/environment/items/objects/notice-board.c", "south");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ashgate-ford/16x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ashgate-ford/15x2.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/inspection/queue-lane.c");
}

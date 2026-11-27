//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/tundra.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "south");
    addItem("/lib/environment/items/objects/flagpole.c", "east");
    addDecorator("forest trail T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/16x3.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/15x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/17x2.c");
}

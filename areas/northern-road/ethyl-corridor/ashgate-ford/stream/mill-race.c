//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/meadow.c");
    addFeature("/lib/environment/features/water/stream.c", "south");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addDecorator("village east-west road");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/ford-stones.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/east-bank.c");
}

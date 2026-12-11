//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/water/stream.c", "north");
    addDecorator("village road corner NW");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/mill-race.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/stream/sluice-wall.c");
    addExit("down",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/fordhouse/12x0.c");
}

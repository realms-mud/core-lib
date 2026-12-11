//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "north");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addDecorator("village road T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/ashgate-ford/10x9.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ashgate-ford/9x8.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/ashgate-ford/crofts/south-track.c");
}

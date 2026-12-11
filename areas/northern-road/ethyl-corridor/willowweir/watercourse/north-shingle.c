//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addFeature("/lib/environment/features/water/stream.c", "east");
    addDecorator("village north-south road");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/ford.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/willowweir/watercourse/reed-pool.c");
}

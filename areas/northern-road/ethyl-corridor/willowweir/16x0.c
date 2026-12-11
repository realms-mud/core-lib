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
    addFeature("/lib/environment/features/trees/oak-stand.c", "north");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/willowweir/16x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/willowweir/15x0.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/willowweir/orchard/north-track.c");
}

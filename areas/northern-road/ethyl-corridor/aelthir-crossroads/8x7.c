//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/trees/oak-stand.c", "north");
    addDecorator("village road T-south");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x8.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x7.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/7x7.c");
}

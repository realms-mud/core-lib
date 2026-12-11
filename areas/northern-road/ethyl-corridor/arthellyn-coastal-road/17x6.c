//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/trees/willow-stand.c", "south");
    addDecorator("village road T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x6.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/16x6.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/17x5.c");
}

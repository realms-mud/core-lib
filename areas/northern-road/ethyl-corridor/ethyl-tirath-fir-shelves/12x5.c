//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/trees/fir-stand.c", "north");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/12x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/13x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/11x5.c");
}

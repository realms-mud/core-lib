//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/trees/balsam-fir-stand.c", "east");
    addDecorator("village road corner NW");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/16x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/15x5.c");
}

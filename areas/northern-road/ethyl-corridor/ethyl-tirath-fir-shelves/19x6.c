//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner NW");
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/water/stream.c", "north");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/18x6.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/19x5.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    addDecorator("village road corner NE");
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/water/spring.c", "south");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/10x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-fir-shelves/9x7.c");
}

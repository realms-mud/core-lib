//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/trees/pine-stand.c", "north");
    addDecorator("village road corner NE");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x4.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/8x3.c");
}

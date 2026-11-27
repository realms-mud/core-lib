//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/trees/ash-stand.c", "south");
    addDecorator("village road corner NE");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/15x3.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/16x2.c");
}

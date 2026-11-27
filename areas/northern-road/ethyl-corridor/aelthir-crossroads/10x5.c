//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-hill.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addDecorator("village east-west road");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/11x5.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/aelthir-crossroads/9x5.c");
}

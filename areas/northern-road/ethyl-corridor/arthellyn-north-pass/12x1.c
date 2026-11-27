//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addDecorator("forest trail T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/12x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/13x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/11x1.c");
}

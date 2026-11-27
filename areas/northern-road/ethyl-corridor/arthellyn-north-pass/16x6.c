//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/ridge.c", "south");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "north");
    addDecorator("forest trail T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/16x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/15x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-north-pass/17x6.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("hill trail north-east bend");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/water/gulley-creek.c", "south");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/13x6.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/12x5.c");
}

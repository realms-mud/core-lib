//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-shoreline.c");
    addDecorator("farm path south-east bend");
    addFeature("/lib/environment/features/paths/gravel-road.c", "south");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/12x6.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-arthellyn-coves/13x5.c");
}

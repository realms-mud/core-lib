//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/trees/paper-birch-stand.c",
        "west");
    addDecorator("village north-south road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x2.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x0.c");
}

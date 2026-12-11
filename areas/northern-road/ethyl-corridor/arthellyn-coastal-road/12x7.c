//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/trees/alder-stand.c", "south");
    addDecorator("village east-west road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/12x8.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/13x7.c");
}

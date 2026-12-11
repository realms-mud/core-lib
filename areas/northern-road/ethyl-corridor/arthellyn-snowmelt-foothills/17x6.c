//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/trees/fir-stand.c", "south");
    addDecorator("village road T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x6.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x6.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/17x5.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/water/brook.c", "south");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/13x8.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x7.c");
}

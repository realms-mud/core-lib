//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/road.c", "south");
    addFeature("/lib/environment/features/landforms/ridge.c", "east");
    addDecorator("village north-south road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/12x1.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/12x9.c");
}

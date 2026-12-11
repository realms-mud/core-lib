//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "east");
    addFeature("/lib/environment/features/water/shallow-ford.c", "south");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/9x9.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/8x8.c");
}

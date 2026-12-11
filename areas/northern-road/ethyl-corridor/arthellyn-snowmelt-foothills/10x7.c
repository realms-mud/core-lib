//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/water/spring.c", "north");
    addItem("/lib/environment/items/lighting/hearth.c", "south");
    addDecorator("village cottage");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/10x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/9x7.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/bluff.c", "east");
    addDecorator("village road corner NW");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/19x7.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/20x6.c");
}

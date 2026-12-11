//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/landforms/crag.c", "south");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x7.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/18x7.c");
}

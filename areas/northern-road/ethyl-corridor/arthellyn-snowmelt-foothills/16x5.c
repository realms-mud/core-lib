//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/crag.c", "south");
    addFeature("/lib/environment/features/quarries/bauxite.c", "north");
    addDecorator("village road corner SW");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x4.c");
}

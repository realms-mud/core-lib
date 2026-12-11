//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/landforms/hillock.c", "north");
    addItem("/lib/environment/items/furniture/bench.c", "south");
    addDecorator("village east-west road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/16x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-snowmelt-foothills/15x1.c");
}

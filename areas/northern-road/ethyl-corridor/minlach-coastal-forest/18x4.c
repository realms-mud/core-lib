//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/water/brook.c", "south");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addDecorator("forest trail south-east");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/18x5.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/19x4.c");
}

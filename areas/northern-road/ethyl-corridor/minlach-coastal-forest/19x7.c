//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/vegetation/ash-coppice.c",
        "south");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addDecorator("forest trail south-west");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/19x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/18x7.c");
}

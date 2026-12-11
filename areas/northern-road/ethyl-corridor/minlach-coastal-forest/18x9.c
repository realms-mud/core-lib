//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/water/spring.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "north");
    addDecorator("forest trail north-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/17x9.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/18x8.c");
}

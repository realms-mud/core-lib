//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addDecorator("forest trail T-north");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/13x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/11x3.c");
}

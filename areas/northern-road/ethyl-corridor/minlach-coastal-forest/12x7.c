//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("forest trail T-east");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/13x7.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x6.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x8.c");
}

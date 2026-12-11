//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/water/spring.c", "west");
    addDecorator("forest trail north-south");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/9x3.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/9x5.c");
}

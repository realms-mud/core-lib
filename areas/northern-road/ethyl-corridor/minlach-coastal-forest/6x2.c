//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/water/spring.c");
    addFeature("/lib/environment/features/paths/trail.c");
    addDecorator("forest trail north-south");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/6x1.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/6x3.c");
}

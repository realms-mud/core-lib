//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/clearing.c", "north");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("forest trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/16x0.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/14x0.c");
}

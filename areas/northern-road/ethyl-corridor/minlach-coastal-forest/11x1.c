//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/trees/cedar-stand.c", "east");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addDecorator("forest trail north-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/10x1.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/11x0.c");
}

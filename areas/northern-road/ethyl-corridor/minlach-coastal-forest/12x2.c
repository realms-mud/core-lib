//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/vegetation/ash-coppice.c",
        "west");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("forest trail north-south");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x1.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x3.c");
}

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
    addFeature("/lib/environment/features/paths/trail.c");
    addDecorator("forest trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/11x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/9x5.c");
}

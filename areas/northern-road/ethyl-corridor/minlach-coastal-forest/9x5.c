//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/vegetation/charcoal-clamp.c",
        "south");
    addDecorator("forest trail north-east");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/10x5.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/9x4.c");
}

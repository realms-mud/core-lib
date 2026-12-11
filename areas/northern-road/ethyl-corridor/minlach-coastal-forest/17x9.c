//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/vegetation/charcoal-clamp.c",
        "south");
    addFeature("/lib/environment/features/paths/road.c");
    addDecorator("forest trail east-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/16x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/18x9.c");
}

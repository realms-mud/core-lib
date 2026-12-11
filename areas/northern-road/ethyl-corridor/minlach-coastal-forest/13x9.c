//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/trees/alder-stand.c", "south");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("forest trail east-west");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/14x9.c");
}

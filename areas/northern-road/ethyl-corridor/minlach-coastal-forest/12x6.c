//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addFeature("/lib/environment/features/trees/alder-stand.c", "west");
    addDecorator("forest trail north-south");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x5.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x7.c");
}

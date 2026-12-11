//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addFeature("/lib/environment/features/trees/pine-stand.c", "south");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addDecorator("forest trail south-east");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/12x2.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-coastal-forest/13x1.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addFeature("/lib/environment/features/trees/apple-stand.c", "south");
    addDecorator("village east-west road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/12x8.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/13x7.c");
}

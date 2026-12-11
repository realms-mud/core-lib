//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/farmland.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/agriculture/fieldstone-wall.c",
        "north");
    addDecorator("village east-west road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/16x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/15x4.c");
}

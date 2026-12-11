//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/water/field-drain.c", "south");
    addDecorator("village east-west road");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/20x9.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-approaches/19x8.c");
}

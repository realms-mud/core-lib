//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/bluff.c", "east");
    addDecorator("village road corner NW");
    addExit("south", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x7.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/19x6.c");
}

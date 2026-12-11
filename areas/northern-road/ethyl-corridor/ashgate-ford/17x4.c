//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/plains.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/landforms/ridge.c", "east");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/ashgate-ford/17x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ashgate-ford/16x4.c");
}

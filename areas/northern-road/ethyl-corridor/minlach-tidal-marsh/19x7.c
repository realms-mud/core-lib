//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/road.c", "west");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "south");
    addDecorator("village road corner SW");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/19x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/18x7.c");
}

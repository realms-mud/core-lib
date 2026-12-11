//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/creek.c", "south");
    addFeature("/lib/environment/features/paths/path.c");
    addDecorator("coast trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/11x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/9x5.c");
}

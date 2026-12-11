//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "north");
    addFeature("/lib/environment/features/paths/path.c");
    addDecorator("coast trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/11x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/9x8.c");
}

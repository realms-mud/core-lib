//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c");
    addFeature("/lib/environment/features/vegetation/peat-bog.c", "south");
    addDecorator("coast trail east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/10x5.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c");
    addFeature("/lib/environment/features/water/stream.c", "west");
    addDecorator("village north-south road");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/6x1.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/6x3.c");
}

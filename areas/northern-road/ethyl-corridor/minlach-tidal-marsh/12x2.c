//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/landforms/hummock.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c");
    addDecorator("village north-south road");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x1.c");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x3.c");
}

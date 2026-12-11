//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/paths/path.c", "west");
    addFeature("/lib/environment/features/water/silted-sluice.c", "north");
    addDecorator("village road T-south");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/12x6.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/13x5.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/11x5.c");
}

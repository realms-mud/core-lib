//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/silted-sluice.c", "west");
    addFeature("/lib/environment/features/paths/path.c", "north");
    addDecorator("village road corner NE");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/11x3.c");
    addExit("north", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/10x2.c");
}

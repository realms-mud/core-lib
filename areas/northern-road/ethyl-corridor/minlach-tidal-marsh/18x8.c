//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/swamp.c");
    addFeature("/lib/environment/features/water/silted-sluice.c", "east");
    addFeature("/lib/environment/features/paths/road.c", "east");
    addDecorator("village road corner SE");
    addExit("south", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/18x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/minlach-tidal-marsh/19x8.c");
}

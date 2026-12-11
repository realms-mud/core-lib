//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addDecorator("forest trail T-south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "south");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/bluff.c", "east");
    addExit("south",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/16x7.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/15x6.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/17x6.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/ridge.c", "east");
    addDecorator("hill trail south-west bend");
    addExit("south", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/16x1.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/15x0.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/17x0.c");
}

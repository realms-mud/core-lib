//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/ice.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/ridge.c", "north");
    addDecorator("hill pass east-west");
    addExit("east", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/16x4.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/14x4.c");
}

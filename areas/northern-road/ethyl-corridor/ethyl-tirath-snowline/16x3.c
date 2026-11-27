//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/tundra.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/crag.c", "east");
    addDecorator("forest trail north-west");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/16x2.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/15x3.c");
}

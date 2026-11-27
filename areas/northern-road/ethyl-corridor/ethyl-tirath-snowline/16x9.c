//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/crag.c", "east");
    addFeature("/lib/environment/features/water/stone-drainage-channel.c",
        "south");
    addDecorator("forest trail north-west");
    addExit("north", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/16x8.c");
    addExit("west", "/areas/northern-road/ethyl-corridor/ethyl-tirath-snowline/15x9.c");
}

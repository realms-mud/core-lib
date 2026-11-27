//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/paths/gravel-road.c", "north");
    addFeature("/lib/environment/features/landforms/crag.c", "east");
    addDecorator("village road corner NW");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/15x7.c");
    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/16x6.c");
}

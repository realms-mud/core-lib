//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/gravel-road.c", "east");
    addFeature("/lib/environment/features/paths/gravel-road.c", "west");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addFeature("/lib/environment/features/quarries/quartzite.c", "south");
    addDecorator("village east-west road");

    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/14x5.c");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/12x5.c");
}

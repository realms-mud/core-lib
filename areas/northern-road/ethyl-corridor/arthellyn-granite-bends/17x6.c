//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "east");
    addFeature("/lib/environment/features/landforms/crag.c", "north");
    addObject("/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/"
        "characters/wenlo-garth.c");
    addDecorator("village east-west road");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/16x6.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/18x6.c");
}

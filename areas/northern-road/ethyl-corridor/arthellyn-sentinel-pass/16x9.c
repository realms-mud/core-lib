//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/landforms/promontory.c", "north");
    addItem("/lib/environment/items/objects/sighting-tube.c", "east");
    addDecorator("village keep tower");
    addObject("/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/characters/"
        "sela-venn.c");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/15x9.c");
}

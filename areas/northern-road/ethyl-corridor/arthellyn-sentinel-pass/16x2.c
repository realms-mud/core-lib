//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "west");
    addFeature("/lib/environment/features/landforms/promontory.c", "east");
    addItem("/lib/environment/items/objects/sighting-tube.c", "north");
    addDecorator("village tree");

    addExit("west",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/15x2.c");
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "south");
    addFeature("/lib/environment/features/landforms/promontory.c", "east");
    addItem("/lib/environment/items/objects/sighting-tube.c", "west");
    addDecorator("village tree");

    addExit("south",
        "/areas/northern-road/ethyl-corridor/arthellyn-sentinel-pass/5x4.c");

    setEncounterLevel(4);
    addRandomCreature(({ "red fox" }));
}

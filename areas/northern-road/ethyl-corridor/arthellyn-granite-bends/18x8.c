//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/rocky-mountain.c");
    addFeature("/lib/environment/features/paths/trail.c", "north");
    addFeature("/lib/environment/features/landforms/knoll.c", "east");
    addItem("/lib/environment/items/objects/fox-tracks.c", "south");
    addDecorator("village tree");

    addExit("north",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/18x7.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/arthellyn-granite-bends/19x8.c");

    setEncounterLevel(3);
    addRandomCreature(({ "red fox" }));
}

//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest-clearing.c");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/trees/birch-stand.c", "south");
    addItem("/lib/environment/items/objects/fox-tracks.c", "northeast");
    addDecorator("village east-west road");
    addExit("west", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/18x9.c");
    addExit("east", "/areas/northern-road/ethyl-corridor/arthellyn-coastal-road/20x9.c");
    setEncounterLevel(3);
    addRandomCreature(({ "red fox" }));
}

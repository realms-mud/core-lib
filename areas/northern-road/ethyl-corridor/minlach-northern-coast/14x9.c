//*****************************************************************************
// Copyright (c) 2017-2026 - Allen Cummings, RealmsMUD. All rights reserved.
//*****************************************************************************
inherit "/lib/environment/environment.c";

/////////////////////////////////////////////////////////////////////////////
public void Setup()
{
    setTerrain("/lib/environment/terrain/forest.c");
    addDecorator("forest trail east-west");
    addFeature("/lib/environment/features/paths/dirt-road.c", "east");
    addFeature("/lib/environment/features/paths/dirt-road.c", "west");
    addFeature("/lib/environment/features/trees/spruce-stand.c", "north");
    addItem("/lib/environment/items/objects/fox-tracks.c", "southwest");
    addExit("west",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/13x9.c");
    addExit("east",
        "/areas/northern-road/ethyl-corridor/minlach-northern-coast/15x9.c");
}
